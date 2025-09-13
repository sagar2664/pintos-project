/* block.c - Block device operations for PintOS */

#include "filesys/block.h"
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

/* All block devices. */
static struct list all_blocks;

/* Initializes the block subsystem. */
void
block_init(void)
{
  list_init(&all_blocks);
}

/* Returns the number of sectors in a block device. */
block_sector_t
block_size(struct block *block)
{
  return block->size;
}

/* Reads sector SECTOR from BLOCK into BUFFER.
   Returns true if successful, false on failure. */
bool
block_read(struct block *block, block_sector_t sector, void *buffer)
{
  return block->ops->read(block, sector, buffer);
}

/* Writes sector SECTOR to BLOCK from BUFFER.
   Returns true if successful, false on failure. */
bool
block_write(struct block *block, block_sector_t sector, const void *buffer)
{
  return block->ops->write(block, sector, buffer);
}

/* Returns the block device with the given NAME, or a null pointer
   if no such device exists. */
struct block *
block_get_by_name(const char *name)
{
  struct list_elem *e;

  for (e = list_begin(&all_blocks); e != list_end(&all_blocks); e = list_next(e))
    {
      struct block *block = list_entry(e, struct block, list_elem);
      if (!strcmp(block->name, name))
        return block;
    }
  return NULL;
}

/* Registers a new block device with the given NAME and OPERATIONS.
   Returns the new block device, or a null pointer on failure. */
struct block *
block_register(const char *name, enum block_type type, const struct block_operations *ops, void *aux)
{
  struct block *block = malloc(sizeof *block);
  if (block != NULL)
    {
      strlcpy(block->name, name, sizeof block->name);
      block->type = type;
      block->ops = ops;
      block->aux = aux;
      list_push_back(&all_blocks, &block->list_elem);
    }
  return block;
}

/* Block device operations. */
static bool
ram_read(struct block *block, block_sector_t sector, void *buffer)
{
  memcpy(buffer, (char *)block->aux + sector * BLOCK_SECTOR_SIZE, BLOCK_SECTOR_SIZE);
  return true;
}

static bool
ram_write(struct block *block, block_sector_t sector, const void *buffer)
{
  memcpy((char *)block->aux + sector * BLOCK_SECTOR_SIZE, buffer, BLOCK_SECTOR_SIZE);
  return true;
}

static const struct block_operations ram_ops = {
  ram_read,
  ram_write
};

/* Creates a RAM block device with the given NAME and SIZE.
   Returns the new block device, or a null pointer on failure. */
struct block *
block_create_ram(const char *name, size_t size)
{
  void *data = malloc(size);
  if (data == NULL)
    return NULL;
  memset(data, 0, size);
  return block_register(name, BLOCK_RAM, &ram_ops, data);
}
