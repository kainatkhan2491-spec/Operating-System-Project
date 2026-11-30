// Display the most recent device errors recorded by the drivers.

#include "kernel/types.h"
#include "kernel/devmon.h"
#include "user/user.h"

static char *
devname(int dev)
{
  if (dev == DEV_CONSOLE)
    return "console";
  if (dev == DEV_DISK)
    return "disk";
  return "unknown";
}

static char *
errname(int type)
{
  switch (type) {
  case DEVERR_LINE_OVERRUN:
    return "LINE_OVERRUN";
  case DEVERR_PARITY:
    return "PARITY";
  case DEVERR_FRAMING:
    return "FRAMING";
  case DEVERR_INPUT_DROP:
    return "INPUT_DROP";
  case DEVERR_DISK_IO:
    return "DISK_IO";
  case DEVERR_DISK_DEVICE:
    return "DISK_DEVICE";
  default:
    return "UNKNOWN";
  }
}

int
main(void)
{
  struct deverr recs[DEVMON_NERR];
  int n, i;

  n = getdeverr(recs, DEVMON_NERR);
  if (n < 0) {
    fprintf(2, "deverr: cannot read device errors\n");
    exit(1);
  }

  printf("seq device error\n");
  for (i = 0; i < n; i++)
    printf("%u %s %s\n", recs[i].seq, devname(recs[i].dev),
           errname(recs[i].type));
  if (n == 0)
    printf("(no device errors observed)\n");
  exit(0);
}
