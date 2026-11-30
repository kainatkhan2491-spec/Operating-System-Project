// Kernel/user interface for device usage, error, and performance monitoring.
// Only devices that xv6 actually drives are represented here: the 16550a
// console (UART0) and the virtio block device (fs.img).

#ifndef XV6_DEVMON_H
#define XV6_DEVMON_H

#include "types.h"

#define DEV_CONSOLE 1 // 16550a UART, used by the xv6 console
#define DEV_DISK    2 // virtio-blk, used by the xv6 file system

#define NDEVMON_DEV 2
#define DEVMON_NERR 32

// Error types that the existing drivers can actually observe.
#define DEVERR_LINE_OVERRUN 1 // UART line-status overrun bit (OE)
#define DEVERR_PARITY       2 // UART line-status parity error bit (PE)
#define DEVERR_FRAMING      3 // UART line-status framing error bit (FE)
#define DEVERR_INPUT_DROP   4 // console input dropped because its buffer was full
#define DEVERR_DISK_IO      5 // virtio-blk request returned a non-zero status
#define DEVERR_DISK_DEVICE  6 // virtio device failed initialization/status check

struct devstat {
  int dev;                 // DEV_CONSOLE or DEV_DISK
  uint reads;              // completed read operations
  uint writes;             // completed write operations
  uint64 bytes_read;       // bytes delivered by read operations
  uint64 bytes_written;    // bytes accepted by write operations
  uint errors;             // errors observed for this device
  uint completed;          // timed operations (disk completions)
  uint64 total_cycles;     // sum of measured operation cycles
  uint64 min_cycles;       // shortest measured operation
  uint64 max_cycles;       // longest measured operation
};

struct deverr {
  uint seq;                // logical sequence number
  int dev;                 // device identifier
  int type;                // DEVERR_* code
};

#endif // XV6_DEVMON_H
