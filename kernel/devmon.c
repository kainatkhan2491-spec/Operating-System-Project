//
// Device monitoring for the two devices xv6 actually drives: the 16550a
// console and virtio-blk.  The existing drivers call the small hooks below;
// no new hardware or emulated device is introduced.
//
// Counters are in-memory only.  Timing uses the RISC-V `time` counter, which
// start.c already makes readable from supervisor mode.
//

#include "types.h"
#include "param.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "proc.h"
#include "devmon.h"

struct {
  struct spinlock lock;
  struct devstat stat[NDEVMON_DEV];
  struct deverr err[DEVMON_NERR];
  uint next; // next error slot
  uint seq;  // total errors ever recorded
} devmon;

static int
devindex(int dev)
{
  if (dev == DEV_CONSOLE)
    return 0;
  if (dev == DEV_DISK)
    return 1;
  return -1;
}

void
devmoninit(void)
{
  int i;

  initlock(&devmon.lock, "devmon");
  memset(devmon.stat, 0, sizeof(devmon.stat));
  memset(devmon.err, 0, sizeof(devmon.err));
  for (i = 0; i < NDEVMON_DEV; i++) {
    devmon.stat[i].dev = i + 1;
    devmon.stat[i].min_cycles = ~0;
  }
  devmon.next = 0;
  devmon.seq = 0;
}

// Called by a driver after a read/write of `bytes` has actually happened.
void
devmon_count(int dev, int write, uint bytes)
{
  int i = devindex(dev);
  struct devstat *s;

  if (i < 0)
    return;
  acquire(&devmon.lock);
  s = &devmon.stat[i];
  if (write) {
    s->writes++;
    s->bytes_written += bytes;
  } else {
    s->reads++;
    s->bytes_read += bytes;
  }
  release(&devmon.lock);
}

// Called by virtio_disk_intr() with the cycles a completed request took.
void
devmon_latency(int dev, uint64 cycles)
{
  int i = devindex(dev);
  struct devstat *s;

  if (i < 0)
    return;
  acquire(&devmon.lock);
  s = &devmon.stat[i];
  s->completed++;
  s->total_cycles += cycles;
  if (cycles < s->min_cycles)
    s->min_cycles = cycles;
  if (cycles > s->max_cycles)
    s->max_cycles = cycles;
  release(&devmon.lock);
}

// Record an error observed by one of the drivers.  Safe to call from an
// interrupt handler: only a spinlock is used.
void
devmon_error(int dev, int type)
{
  int i = devindex(dev);
  struct deverr *e;

  if (i < 0)
    return;
  acquire(&devmon.lock);
  devmon.stat[i].errors++;
  e = &devmon.err[devmon.next % DEVMON_NERR];
  e->seq = ++devmon.seq;
  e->dev = dev;
  e->type = type;
  devmon.next++;
  release(&devmon.lock);
}

// Copy both device records to a user array of struct devstat.
int
devmon_getstat(uint64 addr)
{
  struct proc *p = myproc();
  struct devstat snap[NDEVMON_DEV];

  acquire(&devmon.lock);
  memmove(snap, devmon.stat, sizeof(snap));
  release(&devmon.lock);

  return copyout(p->pagetable, p->sz, addr, (char *)snap, sizeof(snap));
}

// Copy the newest n error records (oldest first among them) to user space.
int
devmon_geterr(uint64 addr, int n)
{
  struct proc *p = myproc();
  struct deverr snap[DEVMON_NERR];
  int count, i, j;

  if (n < 0)
    return -1;
  if (n > DEVMON_NERR)
    n = DEVMON_NERR;

  acquire(&devmon.lock);
  count = devmon.seq < DEVMON_NERR ? (int)devmon.seq : DEVMON_NERR;
  for (i = 0; i < count; i++) {
    j = (int)((devmon.next - count + i) % DEVMON_NERR);
    snap[i] = devmon.err[j];
  }
  release(&devmon.lock);

  if (count == 0)
    return 0;
  if (copyout(p->pagetable, p->sz, addr, (char *)snap,
              count * sizeof(snap[0])) < 0)
    return -1;
  return count;
}
