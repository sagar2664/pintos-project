/* bitmap.c - Bitmap implementation for PintOS */

#include "filesys/bitmap.h"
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

/* A bitmap. */
struct bitmap
{
  size_t bit_cnt;     /* Number of bits. */
  uint8_t *bits;      /* Bits. */
};

/* Creates a bitmap with BIT_CNT bits and returns the bitmap.
   Returns NULL if memory allocation fails. */
struct bitmap *
bitmap_create(size_t bit_cnt)
{
  struct bitmap *b = malloc(sizeof *b);
  if (b != NULL)
    {
      b->bit_cnt = bit_cnt;
      b->bits = calloc(bitmap_bytes(bit_cnt), 1);
      if (b->bits == NULL)
        {
          free(b);
          b = NULL;
        }
    }
  return b;
}

/* Returns the number of bytes needed to store a bitmap with BIT_CNT bits. */
size_t
bitmap_bytes(size_t bit_cnt)
{
  return DIV_ROUND_UP(bit_cnt, 8);
}

/* Returns the number of bits in B. */
size_t
bitmap_size(const struct bitmap *b)
{
  return b->bit_cnt;
}

/* Sets bit IDX in B to VALUE. */
void
bitmap_set(struct bitmap *b, size_t idx, bool value)
{
  ASSERT(b != NULL);
  ASSERT(idx < b->bit_cnt);
  if (value)
    b->bits[idx / 8] |= 1 << (idx % 8);
  else
    b->bits[idx / 8] &= ~(1 << (idx % 8));
}

/* Returns true if bit IDX in B is set, false otherwise. */
bool
bitmap_test(const struct bitmap *b, size_t idx)
{
  ASSERT(b != NULL);
  ASSERT(idx < b->bit_cnt);
  return (b->bits[idx / 8] & (1 << (idx % 8))) != 0;
}

/* Sets the CNT bits starting at START in B to VALUE. */
void
bitmap_set_multiple(struct bitmap *b, size_t start, size_t cnt, bool value)
{
  size_t i;

  ASSERT(b != NULL);
  ASSERT(start <= b->bit_cnt);
  ASSERT(start + cnt <= b->bit_cnt);

  for (i = 0; i < cnt; i++)
    bitmap_set(b, start + i, value);
}

/* Finds and clears a run of CNT consecutive bits in B at or after START.
   If CNT is zero, returns BITMAP_ERROR.
   If no such run exists, returns BITMAP_ERROR.
   Otherwise, returns the index of the first bit in the run. */
size_t
bitmap_scan_and_flip(struct bitmap *b, size_t start, size_t cnt, bool value)
{
  size_t i;

  ASSERT(b != NULL);
  ASSERT(start <= b->bit_cnt);

  if (cnt == 0)
    return BITMAP_ERROR;

  for (i = start; i <= b->bit_cnt - cnt; i++)
    {
      size_t j;
      for (j = 0; j < cnt; j++)
        if (bitmap_test(b, i + j) != value)
          break;
      if (j == cnt)
        {
          bitmap_set_multiple(b, i, cnt, !value);
          return i;
        }
    }
  return BITMAP_ERROR;
}

/* Returns the number of bytes needed to store a bitmap with BIT_CNT bits. */
size_t
bitmap_file_size(size_t bit_cnt)
{
  return bitmap_bytes(bit_cnt);
}

/* Reads a bitmap from FILE.  Returns true if successful, false
   otherwise. */
bool
bitmap_read(struct bitmap *b, struct file *file)
{
  off_t size = bitmap_file_size(b->bit_cnt);
  return file_read_at(file, b->bits, size, 0) == size;
}

/* Writes B to FILE.  Returns true if successful, false otherwise. */
bool
bitmap_write(const struct bitmap *b, struct file *file)
{
  off_t size = bitmap_file_size(b->bit_cnt);
  return file_write_at(file, b->bits, size, 0) == size;
}

/* Marks bit IDX in B. */
void
bitmap_mark(struct bitmap *b, size_t idx)
{
  bitmap_set(b, idx, true);
}

/* Marks bit IDX in B. */
void
bitmap_reset(struct bitmap *b, size_t idx)
{
  bitmap_set(b, idx, false);
}

/* Returns true if bit IDX in B is marked, false otherwise. */
bool
bitmap_isset(const struct bitmap *b, size_t idx)
{
  return bitmap_test(b, idx);
}

/* Returns true if bit IDX in B is reset, false otherwise. */
bool
bitmap_isreset(const struct bitmap *b, size_t idx)
{
  return !bitmap_test(b, idx);
}

/* Destroys bitmap B, freeing its storage. */
void
bitmap_destroy(struct bitmap *b)
{
  if (b != NULL)
    {
      free(b->bits);
      free(b);
    }
}
