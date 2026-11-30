#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

static int longfmt;

char *
fmtname(char *path)
{
  static char buf[DIRSIZ + 1];
  char *p;

  // Find first character after last slash.
  for (p = path + strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  // Return blank-padded name.
  if (strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));
  memset(buf + strlen(p), ' ', DIRSIZ - strlen(p));
  buf[sizeof(buf) - 1] = '\0';
  return buf;
}

// xv6 has no groups: show the effective owner bits and other bits.
static char *
fmtperm(ushort mode, char *buf)
{
  int owner = PERM_OWNER(mode), other = PERM_OTHER(mode);

  buf[0] = (owner & 4) ? 'r' : '-';
  buf[1] = (owner & 2) ? 'w' : '-';
  buf[2] = (owner & 1) ? 'x' : '-';
  buf[3] = ' ';
  buf[4] = (other & 4) ? 'r' : '-';
  buf[5] = (other & 2) ? 'w' : '-';
  buf[6] = (other & 1) ? 'x' : '-';
  buf[7] = 0;
  return buf;
}

static void
printentry(char *name, struct stat *st)
{
  char perm[8];

  if (longfmt)
    printf("%s 0x%x u=%d %d %d %d %s\n", fmtperm(st->mode, perm), st->mode,
           st->uid, st->type, st->ino, (int)st->size, name);
  else
    printf("%s %d %d %d\n", name, st->type, st->ino, (int)st->size);
}

void
ls(char *path)
{
  char buf[512], *p;
  int fd = -1;
  struct dirent de;
  struct stat st;

  // stat() does not require read permission, so permissions stay visible
  // even for a file whose mode is 0000.
  if (statpath(path, &st) < 0) {
    fprintf(2, "ls: cannot stat %s\n", path);
    return;
  }

  switch (st.type) {
  case T_DEVICE:
  case T_FILE:
    printentry(fmtname(path), &st);
    break;

  case T_DIR:
    if ((fd = open(path, O_RDONLY)) < 0) {
      fprintf(2, "ls: cannot open %s\n", path);
      return;
    }
    if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf) {
      printf("ls: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/';
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
      if (de.inum == 0)
        continue;
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;
      if (statpath(buf, &st) < 0) {
        printf("ls: cannot stat %s\n", buf);
        continue;
      }
      printentry(fmtname(buf), &st);
    }
    break;
  }
  if (fd >= 0)
    close(fd);
}

int
main(int argc, char *argv[])
{
  int i;

  if (argc > 1 && strcmp(argv[1], "-l") == 0) {
    longfmt = 1;
    argc--;
    argv++;
  }

  if (argc < 2) {
    ls(".");
    exit(0);
  }
  for (i = 1; i < argc; i++)
    ls(argv[i]);
  exit(0);
}
