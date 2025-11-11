#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  if(argc < 4){
    printf("usage: memory-user start_mib step_mib count\n");
    exit(1);
  }
  int start = atoi(argv[1]);
  int step  = atoi(argv[2]);
  int cnt   = atoi(argv[3]);

  for(int i = 0; i < cnt; i++){
    int mib = start + i*step;
    uint64 bytes = (uint64)mib * 1024ULL * 1024ULL;

    printf("allocating 0x%p mebibytes\n", (void*)(uint64)mib);
    char *p = (char*)malloc(bytes);
    printf("malloc returned 0x%p\n", p);
    if(!p){
      printf("malloc failed\n");
      break;
    }

    //  first case: default = do not touch
    // second case: touch every page
    // for(uint64 off = 0; off < bytes; off += 4096) p[off] = 1, (void)0;
        // printf("Touched all pages in %d MiB\n", mib);
    // third case: touch ~1/16 pages 
    for(uint64 off = 0; off < bytes; off += 4096*16) p[off] = 1, (void)0;
        printf("Touched ~1/16 of pages in %d MiB\n", mib);

    sleep(10); // time to run `free` between iterations
    printf("freeing 0x%p mebibytes\n", (void*)(uint64)mib);
    free(p);
  }
  exit(0);
}