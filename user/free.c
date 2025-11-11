#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]){
  uint64 b = freepmem();
  if(argc == 2 && strcmp(argv[1], "-m") == 0)
    printf("Free memory : %d MB\n", (int)(b / (1024*1024)));
  else
    printf("Free memory : %p bytes\n", (void*)b); // hex print
  exit(0);
}