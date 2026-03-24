#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

char*
getStateByint(int s)
{
  switch (s) {
    case 0: return "unused";
    case 1: return "used";
    case 2: return "sleep";
    case 3: return "runble";
    case 4: return "run";
    case 5: return "zombie";
    default: return "-1";
  }
}

int
main(int argc, char *argv[])
{
  fprintf(1, "pid,state,name\n");

  if(argc == 1){
    ps(0);
  }else{
    for(int i=1; i<argc; i++) {
      ps(atoi(argv[i]));
    }
  }
  return 0;
}