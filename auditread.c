#include "types.h"
#include "stat.h"
#include "user.h"

int main(void){
  int r = auditread();
  if(r < 0)
    printf(1, "auditread: permission denied (not admin)\n");
  exit();
}
