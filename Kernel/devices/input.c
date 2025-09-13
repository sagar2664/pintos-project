/* input.c - Input handling for PintOS */

#include "devices/input.h"
#include "threads/interrupt.h"
#include "threads/synch.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <debug.h>

/* Input buffer. */
static struct ring_buffer input_buffer;

/* Lock for input operations. */
static struct lock input_lock;

/* Initializes the input system. */
void
input_init(void)
{
  lock_init(&input_lock);
  ring_buffer_init(&input_buffer);
}

/* Returns the next character from the input buffer. */
uint8_t
input_getc(void)
{
  uint8_t c;
  
  lock_acquire(&input_lock);
  while (ring_buffer_empty(&input_buffer))
    {
      lock_release(&input_lock);
      thread_yield();
      lock_acquire(&input_lock);
    }
  c = ring_buffer_get(&input_buffer);
  lock_release(&input_lock);
  
  return c;
}

/* Ring buffer for input. */
struct ring_buffer
{
  uint8_t buffer[256];
  size_t head;
  size_t tail;
  size_t count;
};

/* Initializes a ring buffer. */
void
ring_buffer_init(struct ring_buffer *rb)
{
  rb->head = 0;
  rb->tail = 0;
  rb->count = 0;
}

/* Returns true if the ring buffer is empty. */
bool
ring_buffer_empty(const struct ring_buffer *rb)
{
  return rb->count == 0;
}

/* Returns true if the ring buffer is full. */
bool
ring_buffer_full(const struct ring_buffer *rb)
{
  return rb->count == sizeof rb->buffer;
}

/* Adds a character to the ring buffer. */
void
ring_buffer_put(struct ring_buffer *rb, uint8_t c)
{
  if (!ring_buffer_full(rb))
    {
      rb->buffer[rb->tail] = c;
      rb->tail = (rb->tail + 1) % sizeof rb->buffer;
      rb->count++;
    }
}

/* Gets a character from the ring buffer. */
uint8_t
ring_buffer_get(struct ring_buffer *rb)
{
  uint8_t c;
  
  if (!ring_buffer_empty(rb))
    {
      c = rb->buffer[rb->head];
      rb->head = (rb->head + 1) % sizeof rb->buffer;
      rb->count--;
    }
  else
    {
      c = 0;
    }
  
  return c;
}
