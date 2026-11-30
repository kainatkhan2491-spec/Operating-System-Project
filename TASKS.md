# Project Task Cards

Exactly two main task cards for this phase.

## Card 1 — File System Management

**Status:** Done — built, booted, and verified in QEMU; `permtest`, ownership
checks, audit output, and persistence across reboot all pass.

**Scope:** File permissions (rwx, chmod, kernel enforcement, display), file ownership
(assign/display/change with authorization, persistent metadata, kernel checks), and
file access audit logging (OPEN/READ/WRITE/UNLINK/CHMOD/EXEC plus denials, with PID,
filename, and sequence number).

**Definition of done:** Builds, boots in QEMU, `permtest` passes, ownership checks and
audit log verified, README updated, committed and pushed to `myproject/riscv`.

## Card 2 — Device Driver Management

**Status:** Done — built, booted, and verified in QEMU; `devtest`, `devstat`,
and `deverr` verified, including a real console input-drop error record.

**Scope:** Usage monitoring for the real xv6/QEMU devices (16550a console and virtio
block device), error tracking (type, device id, sequence), and performance statistics
(counts plus cycle timing where the driver can measure it), with user commands.

**Definition of done:** Builds, boots in QEMU, `devtest`/`devstat`/`deverr` verified,
limitations documented, committed and pushed to `myproject/riscv`.
