// Kernel/user interface for the lightweight file access audit log.

#include "fs.h"

#define AUDIT_NREC 64

// High bit marks an operation that was denied by a permission check.
#define AUDIT_DENIED 0x80

#define AUDIT_OPEN   1
#define AUDIT_READ   2
#define AUDIT_WRITE  3
#define AUDIT_UNLINK 4
#define AUDIT_CHMOD  5
#define AUDIT_EXEC   6
#define AUDIT_CHOWN  7

struct auditrec {
  uint seq;              // logical event sequence (timestamp substitute)
  uint pid;              // process that performed the operation
  uchar op;              // AUDIT_* code, possibly | AUDIT_DENIED
  char name[DIRSIZ + 1]; // final path component (filename)
};
