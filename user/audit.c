#include "kernel/types.h"
#include "kernel/audit.h"
#include "user/user.h"

const char *
opname(uchar op)
{
  switch (op & ~AUDIT_DENIED) {
  case AUDIT_OPEN:
    return "OPEN";
  case AUDIT_READ:
    return "READ";
  case AUDIT_WRITE:
    return "WRITE";
  case AUDIT_UNLINK:
    return "UNLINK";
  case AUDIT_CHMOD:
    return "CHMOD";
  case AUDIT_EXEC:
    return "EXEC";
  case AUDIT_CHOWN:
    return "CHOWN";
  default:
    return "UNKNOWN";
  }
}

int
main(void)
{
  struct auditrec recs[AUDIT_NREC];
  int n, i;

  n = getaudit(recs, AUDIT_NREC);
  if (n < 0) {
    fprintf(2, "audit: cannot read access history\n");
    exit(1);
  }

  printf("seq pid op name\n");
  for (i = 0; i < n; i++)
    printf("%u %u %s%s %s\n", recs[i].seq, recs[i].pid,
           (recs[i].op & AUDIT_DENIED) ? "DENIED-" : "", opname(recs[i].op),
           recs[i].name);
  exit(0);
}
