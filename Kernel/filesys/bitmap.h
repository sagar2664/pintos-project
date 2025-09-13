#ifndef FILESYS_BITMAP_H
#define FILESYS_BITMAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "filesys/off_t.h"

/* Bitmap error value. */
#define BITMAP_ERROR SIZE_MAX

/* A bitmap. */
struct bitmap
{
  size_t bit_cnt;     /* Number of bits. */
  uint8_t *bits;      /* Bits. */
};

/* Bitmap functions. */
struct bitmap *bitmap_create(size_t bit_cnt);
size_t bitmap_bytes(size_t bit_cnt);
size_t bitmap_size(const struct bitmap *);
void bitmap_set(struct bitmap *, size_t idx, bool value);
bool bitmap_test(const struct bitmap *, size_t idx);
void bitmap_set_multiple(struct bitmap *, size_t start, size_t cnt, bool value);
size_t bitmap_scan_and_flip(struct bitmap *, size_t start, size_t cnt, bool value);
size_t bitmap_file_size(size_t bit_cnt);
bool bitmap_read(struct bitmap *, struct file *);
bool bitmap_write(const struct bitmap *, struct file *);
void bitmap_mark(struct bitmap *, size_t idx);
void bitmap_reset(struct bitmap *, size_t idx);
bool bitmap_isset(const struct bitmap *, size_t idx);
bool bitmap_isreset(const struct bitmap *, size_t idx);
void bitmap_destroy(struct bitmap *);

#endif /* filesys/bitmap.h */
