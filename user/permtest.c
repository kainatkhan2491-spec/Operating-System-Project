// User-level test for kernel-enforced file permissions.
// It creates two scratch files in the current directory and removes them.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char *childargv[] = {"permtest_exec", "child", 0};

void
fail(const char *msg)
{
  fprintf(2, "permtest: FAIL: %s\n", msg);
  exit(1);
}

int
main(int argc, char *argv[])
{
  char *data = "permtest.dat";
  char *execfile = "permtest_exec";
  char buf[512];
  int fd, r, n, pid, status;
  int in, out;

  if (argc > 1 && strcmp(argv[1], "child") == 0) {
    printf("permtest: child executed\n");
    exit(0);
  }

  printf("permtest: start\n");

  fd = open(data, O_CREATE | O_RDWR | O_TRUNC);
  if (fd < 0)
    fail("create failed");
  if (write(fd, "hello\n", 6) != 6)
    fail("initial write failed");
  close(fd);

  fd = open(data, O_RDONLY);
  if (fd < 0)
    fail("read open failed");
  r = read(fd, buf, sizeof(buf) - 1);
  close(fd);
  if (r != 6 || buf[0] != 'h')
    fail("read returned unexpected data");
  printf("permtest: read allowed with mode 0777\n");

  if (chmod(data, 0444) < 0)
    fail("chmod 0444 failed");

  fd = open(data, O_WRONLY);
  if (fd >= 0) {
    close(fd);
    fail("write open was not denied by mode 0444");
  }
  printf("permtest: write denied by mode 0444\n");

  if (unlink(data) == 0)
    fail("unlink was not denied by mode 0444");
  printf("permtest: unlink denied by mode 0444\n");

  if (chmod(data, 0644) < 0)
    fail("chmod 0644 failed");
  fd = open(data, O_WRONLY);
  if (fd < 0)
    fail("write open denied after chmod 0644");
  if (write(fd, "world\n", 6) != 6)
    fail("write after chmod failed");
  close(fd);
  printf("permtest: write allowed after chmod 0644\n");

  // Permissions are also checked on every read()/write(), not just open().
  fd = open(data, O_RDONLY);
  if (fd < 0)
    fail("read open for open-fd test failed");
  if (chmod(data, 0000) < 0)
    fail("chmod 0000 failed");
  if (read(fd, buf, sizeof(buf) - 1) >= 0) {
    close(fd);
    fail("read was not denied after chmod 0000");
  }
  printf("permtest: read denied after chmod 0000 with open fd\n");
  if (chmod(data, 0644) < 0)
    fail("chmod 0644 after read test failed");
  close(fd);

  fd = open(data, O_WRONLY);
  if (fd < 0)
    fail("write open for open-fd test failed");
  if (chmod(data, 0444) < 0)
    fail("chmod 0444 for open-fd test failed");
  if (write(fd, "nope\n", 5) >= 0) {
    close(fd);
    fail("write was not denied after chmod 0444");
  }
  printf("permtest: write denied after chmod 0444 with open fd\n");
  if (chmod(data, 0644) < 0)
    fail("chmod 0644 after write test failed");
  close(fd);

  // Copy this executable so that exec permission can be tested safely.
  in = open("/permtest", O_RDONLY);
  if (in < 0)
    fail("cannot open /permtest");
  out = open(execfile, O_CREATE | O_WRONLY | O_TRUNC);
  if (out < 0) {
    close(in);
    fail("cannot create exec test file");
  }
  while ((n = read(in, buf, sizeof(buf))) > 0) {
    if (write(out, buf, n) != n)
      fail("copy failed");
  }
  close(in);
  close(out);

  if (chmod(execfile, 0644) < 0)
    fail("chmod 0644 on exec file failed");
  pid = fork();
  if (pid < 0)
    fail("fork failed");
  if (pid == 0) {
    exec(execfile, childargv);
    fprintf(2, "permtest: exec denied as expected\n");
    exit(1);
  }
  wait(&status);
  if (status != 1)
    fail("exec was not denied by mode 0644");
  printf("permtest: exec denied by mode 0644\n");

  if (chmod(execfile, 0744) < 0)
    fail("chmod 0744 on exec file failed");
  pid = fork();
  if (pid < 0)
    fail("fork failed");
  if (pid == 0) {
    exec(execfile, childargv);
    fprintf(2, "permtest: exec failed with mode 0744\n");
    exit(2);
  }
  wait(&status);
  if (status != 0)
    fail("exec was denied by mode 0744");
  printf("permtest: exec allowed by mode 0744\n");

  if (unlink(data) < 0 || unlink(execfile) < 0)
    fail("cleanup failed");
  printf("permtest: PASS\n");
  exit(0);
}
