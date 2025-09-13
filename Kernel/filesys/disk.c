/* disk.c - Disk operations for PintOS */

#include "filesys/disk.h"
#include "filesys/filesys.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* All disks. */
static struct list all_disks;

/* Initializes the disk subsystem. */
void
disk_init(void)
{
  list_init(&all_disks);
}

/* Returns the number of sectors in a disk. */
block_sector_t
disk_size(struct disk *disk)
{
  return disk->size;
}

/* Reads sector SECTOR from DISK into BUFFER.
   Returns true if successful, false on failure. */
bool
disk_read(struct disk *disk, block_sector_t sector, void *buffer)
{
  return disk->ops->read(disk, sector, buffer);
}

/* Writes sector SECTOR to DISK from BUFFER.
   Returns true if successful, false on failure. */
bool
disk_write(struct disk *disk, block_sector_t sector, const void *buffer)
{
  return disk->ops->write(disk, sector, buffer);
}

/* Returns the disk with the given NAME, or a null pointer
   if no such disk exists. */
struct disk *
disk_get_by_name(const char *name)
{
  struct list_elem *e;

  for (e = list_begin(&all_disks); e != list_end(&all_disks); e = list_next(e))
    {
      struct disk *disk = list_entry(e, struct disk, list_elem);
      if (!strcmp(disk->name, name))
        return disk;
    }
  return NULL;
}

/* Registers a new disk with the given NAME and OPERATIONS.
   Returns the new disk, or a null pointer on failure. */
struct disk *
disk_register(const char *name, const struct disk_operations *ops, void *aux)
{
  struct disk *disk = malloc(sizeof *disk);
  if (disk != NULL)
    {
      strlcpy(disk->name, name, sizeof disk->name);
      disk->ops = ops;
      disk->aux = aux;
      list_push_back(&all_disks, &disk->list_elem);
    }
  return disk;
}

/* Disk operations. */
static bool
ram_read(struct disk *disk, block_sector_t sector, void *buffer)
{
  memcpy(buffer, (char *)disk->aux + sector * BLOCK_SECTOR_SIZE, BLOCK_SECTOR_SIZE);
  return true;
}

static bool
ram_write(struct disk *disk, block_sector_t sector, const void *buffer)
{
  memcpy((char *)disk->aux + sector * BLOCK_SECTOR_SIZE, buffer, BLOCK_SECTOR_SIZE);
  return true;
}

static const struct disk_operations ram_ops = {
  ram_read,
  ram_write
};

/* Creates a RAM disk with the given NAME and SIZE.
   Returns the new disk, or a null pointer on failure. */
struct disk *
disk_create_ram(const char *name, size_t size)
{
  void *data = malloc(size);
  if (data == NULL)
    return NULL;
  memset(data, 0, size);
  return disk_register(name, &ram_ops, data);
}
