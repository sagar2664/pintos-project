/* interrupt.c - Interrupt handling for PintOS */

#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include "intrinsic.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <debug.h>

/* Interrupt descriptor table. */
static struct intr_desc intr_descs[INTR_CNT];

/* External interrupt controller. */
static void pic_init(void);
static void pic_end_of_interrupt(int irq);

/* Interrupt statistics. */
static long long int_cnt[INTR_CNT];
static long long int_total;

/* Interrupt control. */
static enum intr_level intr_level;
static bool intr_yield_on_return;

/* Initializes the interrupt system. */
void
intr_init(void)
{
  int i;

  /* Initialize interrupt descriptor table. */
  for (i = 0; i < INTR_CNT; i++)
    {
      intr_descs[i].handler = NULL;
      intr_descs[i].name = "unknown";
    }

  /* Initialize interrupt controller. */
  pic_init();

  /* Initialize interrupt control. */
  intr_level = INTR_ON;
  intr_yield_on_return = false;
}

/* Registers an interrupt handler. */
void
intr_register_int(uint8_t vec_no, int dpl, enum intr_level level,
                  intr_handler_func *handler, const char *name)
{
  ASSERT(vec_no < INTR_CNT);
  ASSERT(dpl >= 0 && dpl <= 3);
  ASSERT(level == INTR_OFF || level == INTR_ON);

  intr_descs[vec_no].handler = handler;
  intr_descs[vec_no].name = name;
}

/* Returns true if we are running in an interrupt context. */
bool
intr_context(void)
{
  return intr_level == INTR_OFF;
}

/* Enables interrupts. */
void
intr_enable(void)
{
  intr_level = INTR_ON;
  asm("sti");
}

/* Disables interrupts. */
void
intr_disable(void)
{
  asm("cli");
  intr_level = INTR_OFF;
}

/* Returns the current interrupt level. */
enum intr_level
intr_get_level(void)
{
  return intr_level;
}

/* Sets the interrupt level to LEVEL. */
enum intr_level
intr_set_level(enum intr_level level)
{
  enum intr_level old_level = intr_level;
  intr_level = level;
  if (level == INTR_ON)
    asm("sti");
  else
    asm("cli");
  return old_level;
}

/* Yields the CPU on the next interrupt. */
void
intr_yield_on_return(void)
{
  intr_yield_on_return = true;
}

/* Returns the name of interrupt VEC. */
const char *
intr_name(uint8_t vec)
{
  if (vec < INTR_CNT)
    return intr_descs[vec].name;
  else
    return "unknown";
}

/* Dumps interrupt frame F. */
void
intr_dump_frame(const struct intr_frame *f)
{
  printf("Interrupt frame at %p:\n", f);
  printf("  rax = %016llx\n", f->rax);
  printf("  rbx = %016llx\n", f->rbx);
  printf("  rcx = %016llx\n", f->rcx);
  printf("  rdx = %016llx\n", f->rdx);
  printf("  rsi = %016llx\n", f->rsi);
  printf("  rdi = %016llx\n", f->rdi);
  printf("  rbp = %016llx\n", f->rbp);
  printf("  rsp = %016llx\n", f->rsp);
  printf("  r8  = %016llx\n", f->r8);
  printf("  r9  = %016llx\n", f->r9);
  printf("  r10 = %016llx\n", f->r10);
  printf("  r11 = %016llx\n", f->r11);
  printf("  r12 = %016llx\n", f->r12);
  printf("  r13 = %016llx\n", f->r13);
  printf("  r14 = %016llx\n", f->r14);
  printf("  r15 = %016llx\n", f->r15);
  printf("  rip = %016llx\n", f->rip);
  printf("  rflags = %016llx\n", f->rflags);
  printf("  cs = %04x\n", f->cs);
  printf("  ss = %04x\n", f->ss);
  printf("  ds = %04x\n", f->ds);
  printf("  es = %04x\n", f->es);
}

/* Interrupt handler. */
static void
intr_handler(struct intr_frame *f)
{
  uint8_t vec_no = f->vec_no;
  
  if (vec_no < INTR_CNT && intr_descs[vec_no].handler != NULL)
    {
      intr_descs[vec_no].handler(f);
      int_cnt[vec_no]++;
      int_total++;
    }
  else
    {
      printf("Unexpected interrupt %d\n", vec_no);
      intr_dump_frame(f);
      PANIC("Unexpected interrupt");
    }
  
  if (intr_yield_on_return)
    {
      intr_yield_on_return = false;
      thread_yield();
    }
}

/* External interrupt controller. */
static void
pic_init(void)
{
  /* Initialize PIC */
  outb(0x20, 0x11);  /* ICW1 */
  outb(0x21, 0x20);  /* ICW2 */
  outb(0x21, 0x04);  /* ICW3 */
  outb(0x21, 0x01);  /* ICW4 */
  
  outb(0xa0, 0x11);  /* ICW1 */
  outb(0xa1, 0x28);  /* ICW2 */
  outb(0xa1, 0x02);  /* ICW3 */
  outb(0xa1, 0x01);  /* ICW4 */
  
  /* Enable all interrupts */
  outb(0x21, 0x00);
  outb(0xa1, 0x00);
}

static void
pic_end_of_interrupt(int irq)
{
  if (irq >= 8)
    outb(0xa0, 0x20);
  outb(0x20, 0x20);
}

/* I/O port operations. */
static inline uint8_t
inb(uint16_t port)
{
  uint8_t data;
  asm volatile("inb %w1, %b0" : "=a" (data) : "Nd" (port));
  return data;
}

static inline void
outb(uint16_t port, uint8_t data)
{
  asm volatile("outb %b0, %w1" : : "a" (data), "Nd" (port));
}

/* Constants. */
#define INTR_CNT 256
