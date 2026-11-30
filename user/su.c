// Switch identity and replace this process with a shell running as that uid.
// A plain `setuid UID` command would only affect the short-lived command
// process; `su` gives the user an interactive shell with the new identity.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *s;
  int uid = 0;
  char *shargv[] = {"sh", 0};

  if (argc != 2) {
    fprintf(2, "usage: su UID\n");
    exit(1);
  }

  for (s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '7') {
      fprintf(2, "su: invalid uid %s\n", argv[1]);
      exit(1);
    }
    uid = uid * 10 + (*s - '0');
    if (uid > UID_MAX) {
      fprintf(2, "su: uid out of range\n");
      exit(1);
    }
  }

  if (setuid(uid) < 0) {
    fprintf(2, "su: cannot change uid to %d\n", uid);
    exit(1);
  }

  exec("/sh", shargv);
  fprintf(2, "su: exec /sh failed\n");
  exit(1);
}
