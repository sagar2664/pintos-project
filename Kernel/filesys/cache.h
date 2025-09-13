#ifndef FILESYS_CACHE_H
#define FILESYS_CACHE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "filesys/off_t.h"

/* Cache functions. */
void cache_init(void);
const uint8_t *cache_read(block_sector_t sector);
void cache_write(block_sector_t sector, const uint8_t *data);
void cache_flush(void);

#endif /* filesys/cache.h */
