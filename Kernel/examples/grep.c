/* grep.c - Simple grep program for PintOS */

#include <stdio.h>
#include <syscall.h>
#include <string.h>

int
main(int argc, char *argv[])
{
  int fd;
  char buffer[1024];
  int bytes_read;
  int i, j;
  bool found;
  
  if (argc < 3)
    {
      printf("Usage: grep <pattern> <file>\n");
      return 1;
    }
  
  fd = open(argv[2]);
  if (fd < 0)
    {
      printf("grep: %s: No such file or directory\n", argv[2]);
      return 1;
    }
  
  while ((bytes_read = read(fd, buffer, sizeof buffer)) > 0)
    {
      for (i = 0; i < bytes_read; i++)
        {
          if (buffer[i] == '\n')
            {
              buffer[i] = '\0';
              found = false;
              
              for (j = 0; j < i; j++)
                {
                  if (strstr(&buffer[j], argv[1]))
                    {
                      found = true;
                      break;
                    }
                }
              
              if (found)
                printf("%s\n", buffer);
              
              memmove(buffer, &buffer[i + 1], bytes_read - i - 1);
              bytes_read -= i + 1;
              i = -1;
            }
        }
    }
  
  close(fd);
  return 0;
}

