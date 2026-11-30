#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("uid=%d\n", getuid());
  exit(0);
}
