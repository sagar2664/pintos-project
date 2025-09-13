#ifndef THREADS_PTE_H
#define THREADS_PTE_H

#include <stdint.h>

/* Functions and macros for working with x86-64 page tables.

   See vaddr.h for more information about virtual addresses.
   See the Pintos documentation, section 3.1.4 "Virtual Addresses",
   for more information about virtual vs. physical addresses. */

/* Page table entry bits. */
#define PTE_P 0x001   /* Present. */
#define PTE_W 0x002   /* Writable. */
#define PTE_U 0x004   /* User. */
#define PTE_PWT 0x008 /* Write-through. */
#define PTE_PCD 0x010 /* Cache disabled. */
#define PTE_A 0x020   /* Accessed. */
#define PTE_D 0x040   /* Dirty. */
#define PTE_PS 0x080  /* Page size. */
#define PTE_G 0x100   /* Global. */

/* Page table and page directory constants. */
#define PTSHIFT 12
#define PTBITS 9
#define PTMASK BITMASK(PTSHIFT, PTBITS)

#define PDSHIFT (PTSHIFT + PTBITS)
#define PDBITS 9
#define PDMASK BITMASK(PDSHIFT, PDBITS)

#define PDPTSHIFT (PDSHIFT + PDBITS)
#define PDPTBITS 9
#define PDPTMASK BITMASK(PDPTSHIFT, PDPTBITS)

#define PML4SHIFT (PDPTSHIFT + PDPTBITS)
#define PML4BITS 9
#define PML4MASK BITMASK(PML4SHIFT, PML4BITS)

#define BITMASK(SHIFT, CNT) (((1ul << (CNT)) - 1) << (SHIFT))

/* Page table entry operations. */
static inline uint64_t pte_create(uint64_t *page, bool writable) {
  return (uint64_t) page | PTE_P | (writable ? PTE_W : 0);
}

static inline void *pte_get_page(uint64_t pte) {
  return (void *) (pte & ~0xFFF);
}

static inline bool pte_is_present(uint64_t pte) {
  return (pte & PTE_P) != 0;
}

static inline bool pte_is_writable(uint64_t pte) {
  return (pte & PTE_W) != 0;
}

static inline bool pte_is_user(uint64_t pte) {
  return (pte & PTE_U) != 0;
}

static inline bool pte_is_dirty(uint64_t pte) {
  return (pte & PTE_D) != 0;
}

static inline bool pte_is_accessed(uint64_t pte) {
  return (pte & PTE_A) != 0;
}

#endif /* threads/pte.h */

