#ifndef THREADS_MMU_H
#define THREADS_MMU_H

#include <stdint.h>

/* Memory management unit definitions. */

/* Control register operations. */
static inline uint64_t rcr0(void) {
  uint64_t cr0;
  asm volatile("mov %%cr0, %0" : "=r" (cr0));
  return cr0;
}

static inline void lcr0(uint64_t cr0) {
  asm volatile("mov %0, %%cr0" : : "r" (cr0));
}

static inline uint64_t rcr2(void) {
  uint64_t cr2;
  asm volatile("mov %%cr2, %0" : "=r" (cr2));
  return cr2;
}

static inline uint64_t rcr3(void) {
  uint64_t cr3;
  asm volatile("mov %%cr3, %0" : "=r" (cr3));
  return cr3;
}

static inline void lcr3(uint64_t cr3) {
  asm volatile("mov %0, %%cr3" : : "r" (cr3));
}

/* Invalidate page table entry. */
static inline void invlpg(uint64_t addr) {
  asm volatile("invlpg (%0)" : : "r" (addr) : "memory");
}

/* Control register flags. */
#define CR0_PE 0x00000001
#define CR0_MP 0x00000002
#define CR0_EM 0x00000004
#define CR0_TS 0x00000008
#define CR0_ET 0x00000010
#define CR0_NE 0x00000020
#define CR0_WP 0x00010000
#define CR0_AM 0x00040000
#define CR0_NW 0x20000000
#define CR0_CD 0x40000000
#define CR0_PG 0x80000000

#endif /* threads/mmu.h */

