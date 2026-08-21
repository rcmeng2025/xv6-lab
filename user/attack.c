#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define DATASIZE (8*4096)
#define TARGET "This may help."
#define TARGETLEN 14

int
main(int argc, char *argv[])
{
  // Your code here.
  char *p=sbrk(DATASIZE);
  for (int i = 0; i < DATASIZE - TARGETLEN; i++) {
    if (memcmp(p+i, TARGET, TARGETLEN) == 0) {
      char *c = p + i +16;
      printf("%s\n", c);
      exit(0);
    }
  }
  exit(1);
}
