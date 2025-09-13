/* filesys.c - File system implementation for PintOS */

#include "filesys/filesys.h"
#include "filesys/file.h"
#include "filesys/directory.h"
#include "filesys/inode.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include "devices/disk.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* The file system lock. */
static struct lock fs_lock;

/* Initializes the file system module. */
void
filesys_init(bool format)
{
  fs_device = disk_get(0, 1);
  if (fs_device == NULL)
    PANIC("No file system device found");

  lock_init(&fs_lock);
  inode_init();
  free_map_init();

  if (format)
    do_format();

  free_map_open();
}

/* Shuts down the file system module. */
void
filesys_done(void)
{
  free_map_close();
}

/* Creates a file named NAME with the given INITIAL_SIZE.
   Returns true if successful, false otherwise.
   Fails if a file named NAME already exists,
   or if internal memory allocation fails. */
bool
filesys_create(const char *name, off_t initial_size)
{
  bool success = false;

  lock_acquire(&fs_lock);
  success = inode_create(name, initial_size);
  lock_release(&fs_lock);

  return success;
}

/* Opens the file with the given NAME.
   Returns the new file if successful or a null pointer
   otherwise.
   Fails if no file named NAME exists,
   or if an internal memory allocation fails. */
struct file *
filesys_open(const char *name)
{
  struct file *file = NULL;
  struct inode *inode = NULL;

  lock_acquire(&fs_lock);
  inode = inode_open(name);
  if (inode != NULL)
    file = file_open(inode);
  lock_release(&fs_lock);

  return file;
}

/* Deletes the file named NAME.
   Returns true if successful, false on failure.
   Fails if no file named NAME exists,
   or if an internal error occurs. */
bool
filesys_remove(const char *name)
{
  bool success = false;

  lock_acquire(&fs_lock);
  success = inode_remove(name);
  lock_release(&fs_lock);

  return success;
}

/* Formats the file system. */
static void
do_format(void)
{
  printf("Formatting file system...");
  free_map_create();
  if (!dir_create(ROOT_DIR_SECTOR, 16))
    PANIC("root dir creation failed");
  free_map_close();
  printf(" done.\n");
}
