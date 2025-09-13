/* cp.c - Simple cp program for PintOS */

#include <stdio.h>
#include <syscall.h>

int
main(int argc, char *argv[])
{
  int src_fd, dst_fd;
  char buffer[1024];
  int bytes_read, bytes_written;
  
  if (argc < 3)
    {
      printf("Usage: cp <source> <destination>\n");
      return 1;
    }
  
  src_fd = open(argv[1]);
  if (src_fd < 0)
    {
      printf("cp: %s: No such file or directory\n", argv[1]);
      return 1;
    }
  
  dst_fd = open(argv[2]);
  if (dst_fd >= 0)
    {
      printf("cp: %s: File exists\n", argv[2]);
      close(src_fd);
      close(dst_fd);
      return 1;
    }
  
  if (!create(argv[2], 0))
    {
      printf("cp: %s: Failed to create\n", argv[2]);
      close(src_fd);
      return 1;
    }
  
  dst_fd = open(argv[2]);
  if (dst_fd < 0)
    {
      printf("cp: %s: Failed to open\n", argv[2]);
      close(src_fd);
      return 1;
    }
  
  while ((bytes_read = read(src_fd, buffer, sizeof buffer)) > 0)
    {
      bytes_written = write(dst_fd, buffer, bytes_read);
      if (bytes_written != bytes_read)
        {
          printf("cp: %s: Write error\n", argv[2]);
          break;
        }
    }
  
  close(src_fd);
  close(dst_fd);
  return 0;
}

