#ifndef THREADS_INTERRUPT_H
#define THREADS_INTERRUPT_H

#include <stdbool.h>
#include <stdint.h>

/* Interrupt handling. */

/* Interrupt frame. */
struct intr_frame {
  uint64_t r15;
  uint64_t r14;
  uint64_t r13;
  uint64_t r12;
  uint64_t r11;
  uint64_t r10;
  uint64_t r9;
  uint64_t r8;
  uint64_t rsi;
  uint64_t rdi;
  uint64_t rbp;
  uint64_t rdx;
  uint64_t rcx;
  uint64_t rbx;
  uint64_t rax;
  uint16_t es;
  uint16_t ds;
  uint64_t vec_no;
  uint64_t error_code;
  uint64_t rip;
  uint16_t cs;
  uint64_t rflags;
  uint64_t rsp;
  uint16_t ss;
};

/* Interrupt handler. */
typedef void intr_handler_func(struct intr_frame *);

/* Interrupt descriptor. */
struct intr_desc {
  intr_handler_func *handler;
  const char *name;
};

/* Interrupt control. */
void intr_init(void);
void intr_register_int(uint8_t vec_no, int dpl, enum intr_level,
                       intr_handler_func *, const char *name);
bool intr_context(void);
void intr_yield_on_return(void);

void intr_enable(void);
void intr_disable(void);

enum intr_level {
  INTR_OFF,             /* Interrupts disabled. */
  INTR_ON               /* Interrupts enabled. */
};

enum intr_level intr_get_level(void);
enum intr_level intr_set_level(enum intr_level);
enum intr_level intr_enable(void);
enum intr_level intr_disable(void);

/* Interrupt information. */
const char *intr_name(uint8_t vec);
void intr_dump_frame(const struct intr_frame *);

/* External interrupt controller. */
void pic_init(void);
void pic_end_of_interrupt(int irq);

#endif /* threads/interrupt.h */

