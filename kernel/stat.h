#define T_DIR     1 // Directory
#define T_FILE    2 // File
#define T_DEVICE  3 // Device

// File permission bits.  xv6 has no groups, so the group bits are stored for
// conventional octal notation but the kernel uses only owner and other bits.
// Owner bits apply when the process uid matches the file uid; otherwise the
// "other" bits apply.  uid 0 is an administrator identity for chown/chmod
// authorization, but it does not bypass permission bits.
#define PERM_R       0400
#define PERM_W       0200
#define PERM_X       0100
#define PERM_MASK    0777
#define PERM_DEFAULT 0777

// uid is stored in a signed short on disk; keep it in the positive range.
#define UID_MAX 32767

#define PERM_OWNER(mode) (((mode) & 0700) >> 6)
#define PERM_OTHER(mode) ((mode) & 0007)

// Flags for perm_granted().
#define PERM_NEED_READ  1
#define PERM_NEED_WRITE 2
#define PERM_NEED_EXEC  4

struct stat {
  int dev;     // File system's disk device
  uint ino;    // Inode number
  short type;  // Type of file
  short nlink; // Number of links to file
  ushort mode; // Permission bits (stored in metadata)
  ushort uid;  // Owner id (stored in metadata)
  uint64 size; // Size of file in bytes
};
