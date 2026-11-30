#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *s;
  int uid = 0;

  if (argc != 2) {
    fprintf(2, "usage: setuid UID\n");
    exit(1);
  }

  for (s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '7') {
      fprintf(2, "setuid: invalid uid %s\n", argv[1]);
      exit(1);
    }
    uid = uid * 10 + (*s - '0');
    if (uid > UID_MAX) {
      fprintf(2, "setuid: uid out of range\n");
      exit(1);
    }
  }

  if (setuid(uid) < 0) {
    fprintf(2, "setuid: cannot change uid to %d\n", uid);
    exit(1);
  }
  exit(0);
}
