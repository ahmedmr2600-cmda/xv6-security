#include "types.h"
#include "defs.h"
#include "param.h"
#include "mmu.h"
#include "x86.h"
#include "proc.h"
#include "audit.h"

struct auditentry auditbuf[AUDIT_SIZE];
int auditidx = 0;
int auditcount = 0;

void
audit_add(int pid, int uid, char *action)
{
  int i;
  auditbuf[auditidx].pid = pid;
  auditbuf[auditidx].uid = uid;
  auditbuf[auditidx].tick = 0;
  for(i = 0; i < 31 && action[i]; i++)
    auditbuf[auditidx].action[i] = action[i];
  auditbuf[auditidx].action[i] = 0;
  auditidx = (auditidx + 1) % AUDIT_SIZE;
  auditcount++;
}
