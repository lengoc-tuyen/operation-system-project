#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int a = getpid();
  int b = ugetpid();
  if(a != b){
    printf("ugetpidtest: FAIL parent getpid=%d ugetpid=%d\n", a, b);
    exit(1);
  }

  for(int i = 0; i < 8; i++){
    int pid = fork();
    if(pid < 0){
      printf("ugetpidtest: FAIL fork\n");
      exit(1);
    }
    if(pid == 0){
      if(getpid() != ugetpid()){
        printf("ugetpidtest: FAIL child getpid=%d ugetpid=%d\n", getpid(), ugetpid());
        exit(1);
      }
      exit(0);
    }
    int status = 0;
    wait(&status);
    if(status != 0)
      exit(1);
  }

  printf("getpid=%d ugetpid=%d OK\n", a, b);
  exit(0);
}
