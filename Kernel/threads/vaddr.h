#ifndef THREADS_VADDR_H
#define THREADS_VADDR_H

#include <debug.h>
#include <stdint.h>
#include <stdbool.h>

/* Functions and macros for working with virtual addresses.

   See pte.h for more information about virtual addresses.
   See the Pintos documentation, section 3.1.4 "Virtual Addresses",
   for more information about virtual vs. physical addresses. */

#define BITMASK(SHIFT, CNT) (((1ul << (CNT)) - 1) << (SHIFT))

/* Page offset (bits 0:12). */
#define PGSHIFT 0                          /* Index of first offset bit. */
#define PGBITS  12                         /* Number of offset bits. */
#define PGSIZE  (1 << PGBITS)              /* Bytes in a page. */
#define PGMASK  BITMASK(PGSHIFT, PGBITS)   /* Page offset bits (0:12). */

/* Offset within a page. */
static inline unsigned pg_ofs(const void *va) {
  return (uintptr_t) va & PGMASK;
}

/* Virtual page number. */
static inline uintptr_t pg_no(const void *va) {
  return (uintptr_t) va >> PGBITS;
}

/* Round up to nearest page boundary. */
static inline void *pg_round_up(const void *va) {
  return (void *) (((uintptr_t) va + PGSIZE - 1) & ~PGMASK);
}

/* Round down to nearest page boundary. */
static inline void *pg_round_down(const void *va) {
  return (void *) ((uintptr_t) va & ~PGMASK);
}

/* Base address of the 1:1 kernel virtual mapping.
   Every physical page is mapped at this address plus the
   physical address.  Thus, virtual address 0xC0000000 is mapped
   to physical address 0, virtual address 0xC0000001 is mapped
   to physical address 1, and so on. */
#define LOADER_PHYS_BASE 0xc0000000

/* Returns true if VADDR is a user virtual address. */
static inline bool is_user_vaddr(const void *vaddr) {
  return vaddr < (void *) LOADER_PHYS_BASE;
}

/* Returns true if VADDR is a kernel virtual address. */
static inline bool is_kernel_vaddr(const void *vaddr) {
  return vaddr >= (void *) LOADER_PHYS_BASE;
}

/* Returns kernel virtual address at which physical address PADDR
   is mapped. */
static inline void *ptov(uintptr_t paddr) {
  ASSERT((void *) paddr < (void *) LOADER_PHYS_BASE);
  return (void *) (paddr + LOADER_PHYS_BASE);
}

/* Returns physical address at which kernel virtual address VADDR
   is mapped. */
static inline uintptr_t vtop(const void *vaddr) {
  ASSERT(is_kernel_vaddr(vaddr));
  return (uintptr_t) vaddr - LOADER_PHYS_BASE;
}

#endif /* threads/vaddr.h */

