#ifndef THREADS_INTERRUPT_H
#define THREADS_INTERRUPT_H

#include <stdbool.h>
#include <stdint.h>

/* Interrupts on or off? */
enum intr_level
  {
    INTR_OFF,             /* Interrupts disabled. */
    INTR_ON               /* Interrupts enabled. */
  };

enum intr_level intr_get_level (void);
enum intr_level intr_set_level (enum intr_level);
enum intr_level intr_enable (void);
enum intr_level intr_disable (void);

/* Interrupt stack frame. */
struct intr_frame
  {
    /* Pushed by intr_entry in intr-stubs.S.
       These are the interrupted task's saved registers. */
    uint32_t edi;       /* Saved EDI. */
    uint32_t esi;       /* Saved ESI. */
    uint32_t ebp;       /* Saved EBP. */
    uint32_t esp_dummy; /* Not used. */
    uint32_t ebx;       /* Saved EBX. */
    uint32_t edx;       /* Saved EDX. */
    uint32_t ecx;       /* Saved ECX. */
    uint32_t eax;       /* Saved EAX. */
    uint16_t gs, :16;   /* Saved GS segment register. */
    uint16_t fs, :16;   /* Saved FS segment register. */
    uint16_t es, :16;   /* Saved ES segment register. */
    uint16_t ds, :16;   /* Saved DS segment register. */

    /* Pushed by intrNN_stub in intr-stubs.S. */
    uint32_t vec_no;    /* Interrupt vector number. */

    /* Sometimes pushed by the CPU,
       otherwise zeroed by intrNN_stub. */
    uint32_t error_code; /* Error code. */

    /* Pushed by intrNN_stub in intr-stubs.S.
       This frame pointer exists purely for the benefit of backtrace. */
    uint32_t frame_pointer; /* Saved EBP. */

    /* Pushed by the CPU. */
    uint32_t eip;       /* Saved instruction pointer. */
    uint16_t cs, :16;   /* Code segment. */
    uint32_t eflags;    /* Saved CPU flags. */
    uint32_t esp;       /* Saved stack pointer. */
    uint16_t ss, :16;   /* Stack segment. */
  };

typedef void intr_handler_func (struct intr_frame *);

void intr_init (void);
void intr_register_ext (uint8_t vec, intr_handler_func *, const char *name);
void intr_register_int (uint8_t vec, int dpl, intr_handler_func *,
                        const char *name);
bool intr_context (void);
void intr_yield_on_return (void);

void intr_dump_frame (const struct intr_frame *);
const char *intr_name (uint8_t vec);

#endif /* threads/interrupt.h */
