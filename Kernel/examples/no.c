/* no.c - Simple no program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  const char *word = "n";
  
  if (argc > 1)
    word = argv[1];
  
  while (1)
    {
      printf("%s\n", word);
    }
  
  return 0;
}

