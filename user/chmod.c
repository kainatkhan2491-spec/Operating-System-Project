#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *s;
  int mode = 0;

  if (argc != 3) {
    fprintf(2, "usage: chmod MODE PATH\n");
    exit(1);
  }

  for (s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '7') {
      fprintf(2, "chmod: invalid mode %s\n", argv[1]);
      exit(1);
    }
    mode = mode * 8 + (*s - '0');
  }
  if (mode > PERM_MASK) {
    fprintf(2, "chmod: mode out of range\n");
    exit(1);
  }

  if (chmod(argv[2], mode) < 0) {
    fprintf(2, "chmod: cannot change %s\n", argv[2]);
    exit(1);
  }
  exit(0);
}
