#ifndef USERPROG_PAGEDIR_H
#define USERPROG_PAGEDIR_H

#include <stdbool.h>
#include <stdint.h>

/* Functions and macros for working with page directories. */

#define PTE_P 0x001   /* Present. */
#define PTE_W 0x002   /* Writable. */
#define PTE_U 0x004   /* User. */
#define PTE_PWT 0x008 /* Write-through. */
#define PTE_PCD 0x010 /* Cache disabled. */
#define PTE_A 0x020   /* Accessed. */
#define PTE_D 0x040   /* Dirty. */
#define PTE_PS 0x080  /* Page size. */
#define PTE_G 0x100   /* Global. */

/* Functions defined in pagedir.c. */
uint64_t *pml4_create(void);
void pml4_destroy(uint64_t *pml4);
bool pml4_set_page(uint64_t *pml4, void *upage, void *kpage, bool writable);
void *pml4_get_page(uint64_t *pml4, const void *uaddr);
void pml4_clear_page(uint64_t *pml4, void *upage);
bool pml4_is_dirty(uint64_t *pml4, const void *upage);
void pml4_set_dirty(uint64_t *pml4, const void *upage, bool dirty);
bool pml4_is_accessed(uint64_t *pml4, const void *upage);
void pml4_set_accessed(uint64_t *pml4, const void *upage, bool accessed);
void pml4_activate(uint64_t *pml4);
uint64_t *pml4e_walk(uint64_t *pml4, const uint64_t va, bool create);

/* Helper functions. */
#define PTE_ADDR(pte) ((uint64_t)(pte) & ~0xFFF)
#define pte_create(addr, writable) ((uint64_t)(addr) | PTE_P | (writable ? PTE_W : 0))

#endif /* userprog/pagedir.h */

