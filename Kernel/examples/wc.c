/* wc.c - Simple wc program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  int fd;
  char buffer[1024];
  int bytes_read;
  int lines = 0, words = 0, chars = 0;
  int i;
  bool in_word = false;
  
  if (argc < 2)
    {
      printf("Usage: wc <file>\n");
      return 1;
    }
  
  fd = open(argv[1]);
  if (fd < 0)
    {
      printf("wc: %s: No such file or directory\n", argv[1]);
      return 1;
    }
  
  while ((bytes_read = read(fd, buffer, sizeof buffer)) > 0)
    {
      chars += bytes_read;
      
      for (i = 0; i < bytes_read; i++)
        {
          if (buffer[i] == '\n')
            lines++;
          
          if (buffer[i] == ' ' || buffer[i] == '\t' || buffer[i] == '\n')
            {
              if (in_word)
                {
                  words++;
                  in_word = false;
                }
            }
          else
            in_word = true;
        }
    }
  
  if (in_word)
    words++;
  
  printf("%d %d %d %s\n", lines, words, chars, argv[1]);
  
  close(fd);
  return 0;
}

