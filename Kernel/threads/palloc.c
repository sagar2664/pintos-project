/* palloc.c - Page allocator for PintOS */

#include "threads/palloc.h"
#include "threads/init.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* A simple page allocator. */
static struct lock palloc_lock;
static void *user_pool;
static void *kernel_pool;
static size_t user_page_limit;
static size_t user_page_cnt;

/* Initializes the page allocator. */
void
palloc_init(size_t user_page_limit_)
{
  user_page_limit = user_page_limit_;
  user_page_cnt = 0;
  lock_init(&palloc_lock);
  
  /* Initialize pools */
  user_pool = (void *) 0x100000;  /* 1MB */
  kernel_pool = (void *) 0x200000; /* 2MB */
}

/* Obtains and returns a group of PAGE_CNT contiguous free pages.
   If PAL_USER is set, the pages are obtained from the user pool,
   otherwise from the kernel pool.  If PAL_ZERO is set in FLAGS,
   then the pages are filled with zeros.  If no pages are
   available, returns a null pointer, unless PAL_ASSERT is set in
   FLAGS, in which case the kernel panics. */
void *
palloc_get_multiple(enum palloc_flags flags, size_t page_cnt)
{
  void *pages;
  size_t bytes = page_cnt * PGSIZE;
  
  lock_acquire(&palloc_lock);
  
  if (flags & PAL_USER)
    {
      if (user_page_cnt + page_cnt > user_page_limit)
        {
          lock_release(&palloc_lock);
          return NULL;
        }
      pages = user_pool;
      user_pool += bytes;
      user_page_cnt += page_cnt;
    }
  else
    {
      pages = kernel_pool;
      kernel_pool += bytes;
    }
  
  if (pages == NULL)
    {
      if (flags & PAL_ASSERT)
        PANIC("palloc_get: out of pages");
      lock_release(&palloc_lock);
      return NULL;
    }
  
  if (flags & PAL_ZERO)
    memset(pages, 0, bytes);
  
  lock_release(&palloc_lock);
  return pages;
}

/* Obtains a single free page and returns its kernel virtual
   address.  If PAL_USER is set, the page is obtained from the
   user pool, otherwise from the kernel pool.  If PAL_ZERO is set
   in FLAGS, then the page is filled with zeros.  If no pages are
   available, returns a null pointer, unless PAL_ASSERT is set in
   FLAGS, in which case the kernel panics. */
void *
palloc_get_page(enum palloc_flags flags)
{
  return palloc_get_multiple(flags, 1);
}

/* Frees the PAGE_CNT pages starting at PAGES. */
void
palloc_free_multiple(void *pages, size_t page_cnt)
{
  /* Simple implementation - just mark as free */
  /* In a real implementation, you would track free pages */
}

/* Frees the page at PAGES. */
void
palloc_free_page(void *pages)
{
  palloc_free_multiple(pages, 1);
}
