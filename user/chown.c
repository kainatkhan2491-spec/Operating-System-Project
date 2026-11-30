#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *s;
  int uid = 0;

  if (argc != 3) {
    fprintf(2, "usage: chown UID PATH\n");
    exit(1);
  }

  for (s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '7') {
      fprintf(2, "chown: invalid uid %s\n", argv[1]);
      exit(1);
    }
    uid = uid * 10 + (*s - '0');
    if (uid > UID_MAX) {
      fprintf(2, "chown: uid out of range\n");
      exit(1);
    }
  }

  if (chown(argv[2], uid) < 0) {
    fprintf(2, "chown: cannot change owner of %s\n", argv[2]);
    exit(1);
  }
  exit(0);
}
