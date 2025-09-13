/* fsutil.c - File system utilities for PintOS */

#include "filesys/fsutil.h"
#include "filesys/filesys.h"
#include "filesys/file.h"
#include "filesys/directory.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* File system utilities. */
void
fsutil_ls(void)
{
  struct dir *dir = dir_open_root();
  if (dir != NULL)
    {
      char name[NAME_MAX + 1];
      while (dir_readdir(dir, name))
        printf("%s\n", name);
      dir_close(dir);
    }
}

void
fsutil_cat(const char *file)
{
  struct file *f = filesys_open(file);
  if (f != NULL)
    {
      char buffer[1024];
      int bytes_read;
      while ((bytes_read = file_read(f, buffer, sizeof buffer)) > 0)
        write(1, buffer, bytes_read);
      file_close(f);
    }
  else
    printf("cat: %s: No such file or directory\n", file);
}

void
fsutil_rm(const char *file)
{
  if (filesys_remove(file))
    printf("rm: %s: removed\n", file);
  else
    printf("rm: %s: failed to remove\n", file);
}

void
fsutil_touch(const char *file)
{
  if (filesys_create(file, 0))
    printf("touch: %s: created\n", file);
  else
    printf("touch: %s: failed to create\n", file);
}