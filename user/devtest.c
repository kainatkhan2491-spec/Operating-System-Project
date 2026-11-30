// Generate real disk and console activity for devstat/devtest demonstrations.
// It uses only the existing file system and console device; it creates no
// new devices and reports no simulated hardware.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define CHUNKS   8
#define CHUNKSIZ 512

int
main(void)
{
  char *path = "/devtest.tmp";
  char buf[CHUNKSIZ];
  int fd, i, n, written = 0, readback = 0;

  for (i = 0; i < CHUNKSIZ; i++)
    buf[i] = (char)('a' + (i % 26));

  fd = open(path, O_CREATE | O_RDWR | O_TRUNC);
  if (fd < 0) {
    fprintf(2, "devtest: cannot create %s\n", path);
    exit(1);
  }
  for (i = 0; i < CHUNKS; i++) {
    if (write(fd, buf, CHUNKSIZ) != CHUNKSIZ) {
      fprintf(2, "devtest: write failed\n");
      close(fd);
      exit(1);
    }
    written += CHUNKSIZ;
  }
  close(fd);

  fd = open(path, O_RDONLY);
  if (fd < 0) {
    fprintf(2, "devtest: cannot open %s\n", path);
    exit(1);
  }
  while ((n = read(fd, buf, sizeof(buf))) > 0)
    readback += n;
  close(fd);

  sync(); // push dirty blocks to the virtio disk
  if (unlink(path) < 0) {
    fprintf(2, "devtest: cleanup failed\n");
    exit(1);
  }

  printf("devtest: wrote %d bytes, read %d bytes, synced and removed %s\n",
         written, readback, path);
  exit(0);
}
