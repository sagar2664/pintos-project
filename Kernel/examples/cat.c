/* cat.c - Simple cat program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  int fd;
  char buffer[1024];
  int bytes_read;
  
  if (argc < 2)
    {
      printf("Usage: cat <file>\n");
      return 1;
    }
  
  fd = open(argv[1]);
  if (fd < 0)
    {
      printf("cat: %s: No such file or directory\n", argv[1]);
      return 1;
    }
  
  while ((bytes_read = read(fd, buffer, sizeof buffer)) > 0)
    write(1, buffer, bytes_read);
  
  close(fd);
  return 0;
}

