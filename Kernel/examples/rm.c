/* rm.c - Simple rm program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  if (argc < 2)
    {
      printf("Usage: rm <file>\n");
      return 1;
    }
  
  if (remove(argv[1]))
    printf("rm: %s: removed\n", argv[1]);
  else
    printf("rm: %s: failed to remove\n", argv[1]);
  
  return 0;
}

