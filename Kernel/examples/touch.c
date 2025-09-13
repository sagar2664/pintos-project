/* touch.c - Simple touch program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  if (argc < 2)
    {
      printf("Usage: touch <file>\n");
      return 1;
    }
  
  if (create(argv[1], 0))
    printf("touch: %s: created\n", argv[1]);
  else
    printf("touch: %s: failed to create\n", argv[1]);
  
  return 0;
}

