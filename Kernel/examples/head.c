/* head.c - Simple head program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  int fd;
  char buffer[1024];
  int bytes_read;
  int lines = 0;
  int i;
  
  if (argc < 2)
    {
      printf("Usage: head <file>\n");
      return 1;
    }
  
  fd = open(argv[1]);
  if (fd < 0)
    {
      printf("head: %s: No such file or directory\n", argv[1]);
      return 1;
    }
  
  while ((bytes_read = read(fd, buffer, sizeof buffer)) > 0 && lines < 10)
    {
      for (i = 0; i < bytes_read && lines < 10; i++)
        {
          if (buffer[i] == '\n')
            lines++;
        }
      
      write(1, buffer, bytes_read);
    }
  
  close(fd);
  return 0;
}

