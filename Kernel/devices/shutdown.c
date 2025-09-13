/* shutdown.c - System shutdown for PintOS */

#include "devices/shutdown.h"
#include "threads/interrupt.h"
#include "threads/vaddr.h"
#include "threads/mmu.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <debug.h>

/* Shuts down the system. */
void
shutdown_power_off(void)
{
  /* Disable interrupts. */
  intr_disable();
  
  /* Shutdown the system. */
  outw(0x604, 0x2000);
  
  /* If that didn't work, try the old method. */
  outw(0xB004, 0x2000);
  
  /* If that didn't work, try the even older method. */
  outw(0x4004, 0x3400);
  
  /* If we get here, something went wrong. */
  PANIC("Failed to shutdown");
}

/* Reboots the system. */
void
shutdown_reboot(void)
{
  /* Disable interrupts. */
  intr_disable();
  
  /* Reboot the system. */
  outb(0x64, 0xfe);
  
  /* If we get here, something went wrong. */
  PANIC("Failed to reboot");
}

/* I/O port operations. */
static inline void
outw(uint16_t port, uint16_t data)
{
  asm volatile("outw %w0, %w1" : : "a" (data), "Nd" (port));
}
