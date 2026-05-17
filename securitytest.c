#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

int passed = 0, failed = 0;

void check(char *name, int result, int expect_ok){
  int ok = expect_ok ? (result >= 0) : (result < 0);
  if(ok){ printf(1, "[PASS] %s\n", name); passed++; }
  else  { printf(1, "[FAIL] %s (got %d)\n", name, result); failed++; }
}

int main(void){
  int fd;
  printf(1, "\n=== Medical Device Security Compliance Test ===\n\n");

  // Phase 1 tests
  check("whoami syscall works",        whoami(), 1);
  check("setuid works",                setuid(1), 1);
  check("setgid works",                setgid(1), 1);
  check("setuname works",              setuname("patient"), 1);

  // Phase 2 tests - as patient (uid=1)
  setuid(1);
  fd = open("device/config", O_RDONLY);
  check("Patient blocked from /device/config", fd, 0);
  if(fd >= 0) close(fd);

  fd = open("patient/records", O_RDONLY);
  check("Patient can read /patient/records", fd, 1);
  if(fd >= 0) close(fd);

  fd = open("patient/records", O_WRONLY);
  check("Patient blocked from writing /patient/records", fd, 0);
  if(fd >= 0) close(fd);

  // As doctor (uid=2)
  setuid(2);
  fd = open("dosage/insulin.log", O_RDONLY);
  check("Doctor can read /dosage/insulin.log", fd, 1);
  if(fd >= 0) close(fd);

  fd = open("device/config", O_RDONLY);
  check("Doctor blocked from /device/config", fd, 0);
  if(fd >= 0) close(fd);

  // As admin (uid=0)
  setuid(0);
  fd = open("device/config", O_RDONLY);
  check("Admin can read /device/config", fd, 1);
  if(fd >= 0) close(fd);

  fd = open("dosage/insulin.log", O_RDONLY);
  check("Admin can read /dosage/insulin.log", fd, 1);
  if(fd >= 0) close(fd);

  fd = open("patient/records", O_RDONLY);
  check("Admin can read /patient/records", fd, 1);
  if(fd >= 0) close(fd);

  check("Admin chmod works", chmod("patient/records", 0444), 1);
  check("Admin chown works", chown("patient/records", 1), 1);
  check("Admin useradd works", useradd("newuser","pass123",3), 1);
  check("Admin userdel works", userdel("newuser"), 1);

  // Phase 3 tests
  setuid(1);
  check("Non-admin blocked from auditread", auditread(), 0);
  setuid(0);
  check("Admin can read audit log", auditread(), 1);

  printf(1, "\n=== Results: %d passed, %d failed ===\n", passed, failed);
  if(failed == 0) printf(1, "ALL TESTS PASSED - COMPLIANT\n");
  else            printf(1, "SOME TESTS FAILED\n");
  exit();
}
