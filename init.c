// init: The initial user-level program

#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

char *argv[] = { "login", 0 };
int
main(void)
{
  int pid, wpid;

  if(open("console", O_RDWR) < 0){
    mknod("console", 1, 1);
    open("console", O_RDWR);
  }
  dup(0);  // stdout
  dup(0);  // stderr

  for(;;){
    printf(1, "init: starting sh\n");
    pid = fork();
    if(pid < 0){
      printf(1, "init: fork failed\n");
      exit();
    }
    if(pid == 0){
      mkdir("patient");
      mkdir("dosage");
      mkdir("device");
      mkdir("audit");
      int fd;
      fd = open("device/config", O_CREATE | O_RDWR);
      if(fd >= 0){ write(fd, "ADMIN ONLY\n", 11); close(fd); }
      fd = open("dosage/insulin.log", O_CREATE | O_RDWR);
      if(fd >= 0){ write(fd, "insulin log\n", 12); close(fd); }
      fd = open("patient/records", O_CREATE | O_RDWR);
      if(fd >= 0){ write(fd, "patient records\n", 16); close(fd); }
      fd = open("audit/syscall.log", O_CREATE | O_RDWR);
      if(fd >= 0){ write(fd, "audit log\n", 10); close(fd); }
      exec("login", argv);
      printf(1, "init: exec login failed\n");
      exit();
    }
    while((wpid=wait()) >= 0 && wpid != pid)
      printf(1, "zombie!\n");
  }
}
