/* init.c - Initialization for PintOS */

#include "threads/init.h"
#include "threads/thread.h"
#include "threads/interrupt.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include "threads/palloc.h"
#include "userprog/process.h"
#include "userprog/syscall.h"
#include "userprog/exception.h"
#include "devices/shutdown.h"
#include "devices/input.h"
#include "filesys/filesys.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* Physical memory size. */
size_t init_ram_pages;

/* Base page directory. */
uint64_t *base_pml4;

/* Initializes the operating system kernel. */
void
init(void)
{
  /* Initialize physical memory. */
  init_ram_pages = 0x1000000 / PGSIZE;  /* 16MB */
  
  /* Initialize page allocator. */
  palloc_init(init_ram_pages);
  
  /* Initialize thread system. */
  thread_init();
  
  /* Initialize interrupt system. */
  intr_init();
  
  /* Initialize exception handling. */
  exception_init();
  
  /* Initialize system calls. */
  syscall_init();
  
  /* Initialize file system. */
  filesys_init(false);
  
  /* Initialize base page directory. */
  base_pml4 = pml4_create();
  if (base_pml4 == NULL)
    PANIC("Failed to create base page directory");
  
  /* Start thread scheduling. */
  thread_start();
  
  /* Should never reach here. */
  NOT_REACHED();
}
