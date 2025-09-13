#ifndef THREADS_INIT_H
#define THREADS_INIT_H

#include <debug.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Page allocator. */
void palloc_init(size_t user_page_limit);
void *palloc_get_page(enum palloc_flags);
void *palloc_get_multiple(enum palloc_flags, size_t page_cnt);
void palloc_free_page(void *);
void palloc_free_multiple(void *, size_t page_cnt);

/* Page allocator flags. */
enum palloc_flags {
  PAL_ASSERT = 001,           /* Panic on failure. */
  PAL_ZERO = 002,             /* Zero page contents. */
  PAL_USER = 004              /* User page. */
};

/* Physical memory size. */
extern size_t init_ram_pages;

/* Base page directory. */
extern uint64_t *base_pml4;

#endif /* threads/init.h */

