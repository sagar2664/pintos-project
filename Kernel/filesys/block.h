#ifndef FILESYS_BLOCK_H
#define FILESYS_BLOCK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "filesys/off_t.h"

/* Block device types. */
enum block_type
{
  BLOCK_RAM,        /* RAM disk. */
  BLOCK_HD,         /* Hard disk. */
  BLOCK_CD,         /* CD-ROM. */
  BLOCK_USB         /* USB drive. */
};

/* Block device operations. */
struct block_operations
{
  bool (*read)(struct block *, block_sector_t, void *);
  bool (*write)(struct block *, block_sector_t, const void *);
};

/* A block device. */
struct block
{
  struct list_elem list_elem;  /* Element in all_blocks. */
  char name[16];               /* Block device name. */
  enum block_type type;        /* Type of block device. */
  block_sector_t size;         /* Size in sectors. */
  const struct block_operations *ops; /* Driver operations. */
  void *aux;                   /* Extra data owned by driver. */
};

/* Block device functions. */
void block_init(void);
block_sector_t block_size(struct block *);
bool block_read(struct block *, block_sector_t, void *);
bool block_write(struct block *, block_sector_t, const void *);
struct block *block_get_by_name(const char *);
struct block *block_register(const char *, enum block_type, const struct block_operations *, void *);
struct block *block_create_ram(const char *, size_t);

#endif /* filesys/block.h */
