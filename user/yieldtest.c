#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid = fork();

  if(pid == 0) {
    while(1){
      fprintf(1, "Child\n");
      yield();
    }
  } else {
    while(1){
      fprintf(1, "Parent\n");
      yield();
    }
  }
}