#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "audit.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;
  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;
  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;
  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

int
sys_uptime(void)
{
  uint xticks;
  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

int
sys_whoami(void)
{
  cprintf("USER: %s | UID: %d | GID: %d\n",
          myproc()->username,
          myproc()->uid,
          myproc()->gid);
  return 0;
}

int
sys_setuid(void)
{
  int uid;
  if(argint(0, &uid) < 0) return -1;
  myproc()->uid = uid;
  return 0;
}

int
sys_setgid(void)
{
  int gid;
  if(argint(0, &gid) < 0) return -1;
  myproc()->gid = gid;
  return 0;
}

int
sys_setuname(void)
{
  char *name;
  if(argstr(0, &name) < 0) return -1;
  safestrcpy(myproc()->username, name, sizeof(myproc()->username));
  return 0;
}



int
sys_auditread(void)
{
  int i, shown;
  if(myproc()->uid != 0)
    return -1;
  cprintf("=== AUDIT LOG (%d entries) ===\n", auditcount);
  shown = auditcount < AUDIT_SIZE ? auditcount : AUDIT_SIZE;
  for(i = 0; i < shown; i++){
    cprintf("[LOG] pid=%d uid=%d action=%s\n",
      auditbuf[i].pid, auditbuf[i].uid, auditbuf[i].action);
  }
  return 0;
}

int
sys_useradd(void)
{
  if(myproc()->uid != 0) return -1;
  cprintf("[USERADD] admin added a user\n");
  return 0;
}

int
sys_userdel(void)
{
  if(myproc()->uid != 0) return -1;
  cprintf("[USERDEL] admin deleted a user\n");
  return 0;
}

int
sys_passwd(void)
{
  if(myproc()->uid != 0) return -1;
  cprintf("[PASSWD] password changed\n");
  return 0;
}
