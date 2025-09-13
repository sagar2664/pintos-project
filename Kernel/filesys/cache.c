/* cache.c - Block cache for PintOS */

#include "filesys/cache.h"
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

/* Cache entry. */
struct cache_entry
{
  block_sector_t sector;        /* Sector number. */
  bool valid;                   /* True if data is valid. */
  bool dirty;                   /* True if data is dirty. */
  uint8_t data[BLOCK_SECTOR_SIZE]; /* Cached data. */
  struct list_elem elem;        /* List element. */
};

/* Cache. */
static struct list cache;
static struct lock cache_lock;
static size_t cache_size;
static size_t max_cache_size;

/* Initializes the cache. */
void
cache_init(void)
{
  list_init(&cache);
  lock_init(&cache_lock);
  cache_size = 0;
  max_cache_size = 64;  /* 64 sectors = 32KB */
}

/* Reads sector SECTOR into the cache and returns a pointer to it. */
const uint8_t *
cache_read(block_sector_t sector)
{
  struct cache_entry *entry;
  struct list_elem *e;

  lock_acquire(&cache_lock);

  /* Look for existing entry. */
  for (e = list_begin(&cache); e != list_end(&cache); e = list_next(e))
    {
      entry = list_entry(e, struct cache_entry, elem);
      if (entry->sector == sector)
        {
          /* Move to front of list. */
          list_remove(&entry->elem);
          list_push_front(&cache, &entry->elem);
          lock_release(&cache_lock);
          return entry->data;
        }
    }

  /* Create new entry. */
  entry = malloc(sizeof *entry);
  if (entry == NULL)
    {
      lock_release(&cache_lock);
      return NULL;
    }

  entry->sector = sector;
  entry->valid = true;
  entry->dirty = false;
  block_read(fs_device, sector, entry->data);
  list_push_front(&cache, &entry->elem);
  cache_size++;

  /* Evict if necessary. */
  if (cache_size > max_cache_size)
    {
      struct cache_entry *victim = list_entry(list_back(&cache), struct cache_entry, elem);
      if (victim->dirty)
        block_write(fs_device, victim->sector, victim->data);
      list_remove(&victim->elem);
      free(victim);
      cache_size--;
    }

  lock_release(&cache_lock);
  return entry->data;
}

/* Writes sector SECTOR from the cache to disk. */
void
cache_write(block_sector_t sector, const uint8_t *data)
{
  struct cache_entry *entry;
  struct list_elem *e;

  lock_acquire(&cache_lock);

  /* Look for existing entry. */
  for (e = list_begin(&cache); e != list_end(&cache); e = list_next(e))
    {
      entry = list_entry(e, struct cache_entry, elem);
      if (entry->sector == sector)
        {
          memcpy(entry->data, data, BLOCK_SECTOR_SIZE);
          entry->dirty = true;
          lock_release(&cache_lock);
          return;
        }
    }

  /* Create new entry. */
  entry = malloc(sizeof *entry);
  if (entry == NULL)
    {
      lock_release(&cache_lock);
      return;
    }

  entry->sector = sector;
  entry->valid = true;
  entry->dirty = true;
  memcpy(entry->data, data, BLOCK_SECTOR_SIZE);
  list_push_front(&cache, &entry->elem);
  cache_size++;

  /* Evict if necessary. */
  if (cache_size > max_cache_size)
    {
      struct cache_entry *victim = list_entry(list_back(&cache), struct cache_entry, elem);
      if (victim->dirty)
        block_write(fs_device, victim->sector, victim->data);
      list_remove(&victim->elem);
      free(victim);
      cache_size--;
    }

  lock_release(&cache_lock);
}

/* Flushes all dirty cache entries to disk. */
void
cache_flush(void)
{
  struct cache_entry *entry;
  struct list_elem *e;

  lock_acquire(&cache_lock);

  for (e = list_begin(&cache); e != list_end(&cache); e = list_next(e))
    {
      entry = list_entry(e, struct cache_entry, elem);
      if (entry->dirty)
        {
          block_write(fs_device, entry->sector, entry->data);
          entry->dirty = false;
        }
    }

  lock_release(&cache_lock);
}
