//
// Lightweight, in-memory file access audit log.
// The kernel records open/read/write/unlink/chmod/exec operations here.
// A logical sequence number is used instead of a wall-clock timestamp.
//

#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"
#include "proc.h"
#include "fs.h"
#include "audit.h"

struct {
  struct spinlock lock;
  struct auditrec rec[AUDIT_NREC];
  uint next; // next slot to write
  uint seq;  // total events ever recorded
} auditlog;

void
auditinit(void)
{
  memset(auditlog.rec, 0, sizeof(auditlog.rec));
  auditlog.next = 0;
  auditlog.seq = 0;
  initlock(&auditlog.lock, "auditlog");
}

// Copy the final component of path into name.
void
audit_name(const char *path, char *name, int max)
{
  const char *p, *last;
  int i;

  if (path == 0 || max <= 0) {
    if (max > 0)
      name[0] = 0;
    return;
  }
  for (p = last = path; *p; p++)
    if (*p == '/')
      last = p + 1;
  for (i = 0; i < max - 1 && *last; i++, last++)
    name[i] = *last;
  name[i] = 0;
}

// Record one event. Safe to call while holding an inode sleep lock:
// only a spinlock is acquired here.
void
audit_log(int op, const char *path)
{
  char name[DIRSIZ + 1];
  struct auditrec *r;
  struct proc *p = myproc();

  audit_name(path, name, sizeof(name));

  acquire(&auditlog.lock);
  r = &auditlog.rec[auditlog.next % AUDIT_NREC];
  r->seq = ++auditlog.seq;
  r->pid = p == 0 ? 0 : (uint)p->pid;
  r->op = (uchar)op;
  memmove(r->name, name, sizeof(r->name));
  auditlog.next++;
  release(&auditlog.lock);
}

// Copy the newest n records (oldest first among them) to user address addr.
// Returns the number of records copied.
int
audit_get(uint64 addr, int n)
{
  struct proc *p = myproc();
  struct auditrec snapshot[AUDIT_NREC];
  int count, i, j;

  if (n < 0)
    return -1;
  if (n > AUDIT_NREC)
    n = AUDIT_NREC;

  acquire(&auditlog.lock);
  count = auditlog.seq < AUDIT_NREC ? (int)auditlog.seq : AUDIT_NREC;
  for (i = 0; i < count; i++) {
    j = (int)((auditlog.next - count + i) % AUDIT_NREC);
    snapshot[i] = auditlog.rec[j];
  }
  release(&auditlog.lock);

  if (count == 0)
    return 0;
  if (copyout(p->pagetable, p->sz, addr, (char *)snapshot,
              count * sizeof(snapshot[0])) < 0)
    return -1;
  return count;
}
