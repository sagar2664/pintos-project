#ifndef THREADS_INTRINSIC_H
#define THREADS_INTRINSIC_H

#include <stdint.h>

/* x86-64 intrinsic functions. */

/* Segment selectors. */
#define SEL_UCSEG 0x1b    /* User code segment. */
#define SEL_UDSEG 0x23    /* User data segment. */
#define SEL_KCSEG 0x08    /* Kernel code segment. */
#define SEL_KDSEG 0x10    /* Kernel data segment. */

/* EFLAGS register. */
#define FLAG_IF 0x00000200  /* Interrupt Flag. */
#define FLAG_MBS 0x00000002 /* Must Be Set. */

/* Interrupt return. */
static inline void do_iret(struct intr_frame *tf) {
  __asm __volatile(
      "movq %0, %%rsp\n"
      "movq 0(%%rsp),%%r15\n"
      "movq 8(%%rsp),%%r14\n"
      "movq 16(%%rsp),%%r13\n"
      "movq 24(%%rsp),%%r12\n"
      "movq 32(%%rsp),%%r11\n"
      "movq 40(%%rsp),%%r10\n"
      "movq 48(%%rsp),%%r9\n"
      "movq 56(%%rsp),%%r8\n"
      "movq 64(%%rsp),%%rsi\n"
      "movq 72(%%rsp),%%rdi\n"
      "movq 80(%%rsp),%%rbp\n"
      "movq 88(%%rsp),%%rdx\n"
      "movq 96(%%rsp),%%rcx\n"
      "movq 104(%%rsp),%%rbx\n"
      "movq 112(%%rsp),%%rax\n"
      "addq $120,%%rsp\n"
      "movw 8(%%rsp),%%ds\n"
      "movw 16(%%rsp),%%es\n"
      "addq $32, %%rsp\n"
      "iretq"
      : : "g"((uint8_t *)tf - 8) : "memory");
  panic("iret failed");
}

#endif /* threads/intrinsic.h */

