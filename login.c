#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

struct userentry {
  char username[16];
  unsigned int passhash;
  int uid;
  int gid;
};

static unsigned int
hashpw(char *str)
{
  unsigned int h = 5381;
  int c;
  while((c = *str++))
    h = ((h << 5) + h) + c;
  return h;
}

static struct userentry users[] = {
{"admin",   407908580U,  0, 0},
{"doctor",  4180845617U, 2, 2},
{"patient", 339511072U,  1, 1},
};
static int nusers = 3;

int
main(void)
{
  char username[16];
  char password[32];
  int i, n;

  for(;;){
    printf(1, "\n=== Medical Device OS Login ===\n");
    printf(1, "Username: ");
    memset(username, 0, sizeof(username));
    n = read(0, username, sizeof(username)-1);
    if(n <= 0) continue;
    if(username[n-1] == '\n') username[n-1] = 0;

    printf(1, "Password: ");
    memset(password, 0, sizeof(password));
    n = read(0, password, sizeof(password)-1);
    if(n <= 0) continue;
    if(password[n-1] == '\n') password[n-1] = 0;

    unsigned int h = hashpw(password);
    int found = 0;
    for(i = 0; i < nusers; i++){
      if(strcmp(username, users[i].username) == 0 && h == users[i].passhash){
        found = 1;
        setuid(users[i].uid);
        setgid(users[i].gid);
        setuname(username);
        break;
      }
    }

    if(found){
      printf(1, "Login successful. Welcome, %s (uid=%d)\n", username, users[i].uid);
      char *argv[] = {"sh", 0};
      exec("sh", argv);
      printf(1, "exec sh failed\n");
    } else {
      printf(1, "Login failed. Invalid credentials.\n");
    }
  }
  exit();
}
