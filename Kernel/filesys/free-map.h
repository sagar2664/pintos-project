#ifndef FILESYS_FREE_MAP_H
#define FILESYS_FREE_MAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "filesys/off_t.h"

/* Free map file. */
struct file *free_map_file;

/* Free map functions. */
void free_map_init(void);
void free_map_open(void);
void free_map_close(void);
void free_map_create(void);
bool free_map_allocate(size_t, block_sector_t *);
void free_map_release(block_sector_t, size_t);

#endif /* filesys/free-map.h */
