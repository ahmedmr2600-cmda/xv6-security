#define AUDIT_SIZE 128

struct auditentry {
  int pid;
  int uid;
  int tick;
  char action[32];
};

extern struct auditentry auditbuf[AUDIT_SIZE];
extern int auditidx;
extern int auditcount;

void audit_add(int pid, int uid, char *action);
