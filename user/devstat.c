// Display device usage and performance statistics gathered in the kernel.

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

int
main(void)
{
  struct devstat st[NDEVMON_DEV];
  int i;

  if (getdevstat(st) < 0) {
    fprintf(2, "devstat: cannot read device statistics\n");
    exit(1);
  }

  printf("device reads writes bytes_read bytes_written errors\n");
  for (i = 0; i < NDEVMON_DEV; i++)
    printf("%s %u %u %lu %lu %u\n", devname(st[i].dev), st[i].reads,
           st[i].writes, st[i].bytes_read, st[i].bytes_written, st[i].errors);

  printf("\nperformance (RISC-V time-counter cycles)\n");
  for (i = 0; i < NDEVMON_DEV; i++) {
    if (st[i].completed == 0) {
      printf("%s no timed operations\n", devname(st[i].dev));
    } else {
      printf("%s completed=%u min=%lu avg=%lu max=%lu\n",
             devname(st[i].dev), st[i].completed, st[i].min_cycles,
             st[i].total_cycles / st[i].completed, st[i].max_cycles);
    }
  }
  exit(0);
}
