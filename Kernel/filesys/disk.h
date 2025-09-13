#ifndef FILESYS_DISK_H
#define FILESYS_DISK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "filesys/off_t.h"

/* Disk sector size. */
#define BLOCK_SECTOR_SIZE 512

/* Disk sector number. */
typedef uint32_t block_sector_t;

/* Disk device. */
struct disk
{
  struct list_elem list_elem;  /* Element in all_disks. */
  char name[16];               /* Disk name. */
  block_sector_t size;         /* Size in sectors. */
  const struct disk_operations *ops; /* Driver operations. */
  void *aux;                   /* Extra data owned by driver. */
};

/* Disk operations. */
struct disk_operations
{
  bool (*read)(struct disk *, block_sector_t, void *);
  bool (*write)(struct disk *, block_sector_t, const void *);
};

/* Disk functions. */
void disk_init(void);
block_sector_t disk_size(struct disk *);
bool disk_read(struct disk *, block_sector_t, void *);
bool disk_write(struct disk *, block_sector_t, const void *);
struct disk *disk_get_by_name(const char *);
struct disk *disk_register(const char *, const struct disk_operations *, void *);
struct disk *disk_create_ram(const char *, size_t);

#endif /* filesys/disk.h */
