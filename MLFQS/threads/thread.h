#ifndef THREADS_THREAD_H
#define THREADS_THREAD_H

#include <debug.h>
#include <list.h>
#include <stdint.h>
#include "threads/interrupt.h"

/* States in a thread's life cycle. */
enum thread_status
  {
    THREAD_RUNNING,     /* Running thread. */
    THREAD_READY,       /* Not running but ready to run. */
    THREAD_BLOCKED,     /* Waiting for an event to trigger. */
    THREAD_DYING        /* About to be destroyed. */
  };

/* Thread identifier type.
   You can redefine this to whatever type you like. */
typedef int tid_t;
#define TID_ERROR ((tid_t) -1)          /* Error value for tid_t. */

/* Thread priorities. */
#define PRI_MIN 0                       /* Lowest priority. */
#define PRI_DEFAULT 31                  /* Default priority. */
#define PRI_MAX 63                      /* Highest priority. */

/* A kernel thread or user process.

   Each thread structure is stored in its own 4 kB page.  The
   thread structure itself sits at the very bottom of the page
   (at offset 0).  The rest of the page is reserved for the
   thread's kernel stack, which grows downward from the top of
   the page (at offset 4 kB).  There's no guard page, so the
   stack can overflow into other memory unless the thread
   determines its stack size limit explicitly (as 386 and
   x86-64 do by default).

   The first member of struct thread must be `magic' because
   the initialization code in thread.c assumes that a `struct
   thread' pointer always points to a valid magic value.  This
   is used to detect stack overflow. */
struct thread
  {
    /* Owned by thread.c. */
    tid_t tid;                          /* Thread identifier. */
    enum thread_status status;          /* Thread state. */
    char name[16];                      /* Name (for debugging purposes). */
    uint8_t *stack;                     /* Saved stack pointer. */
    int priority;                       /* Priority. */

    /* Shared between thread.c and synch.c. */
    struct list_elem allelem;           /* List element for all threads list. */

    /* Owned by thread.c. */
    struct list_elem elem;              /* Used in ready queues.  */

    /* Owned by thread.c. */
    struct list_elem sleep_elem;        /* Used in sleepers list. */

#ifdef USERPROG
    /* Owned by userprog/process.c. */
    uint32_t *pagedir;                  /* Page directory. */
#endif

    /* Owned by thread.c. */
    unsigned magic;                     /* Detects stack overflow. */

    /* MLFQS specific fields */
    int nice;                           /* Nice value for MLFQS */
    int recent_cpu;                     /* Recent CPU time (fixed point) */
    int64_t wakeup_time;                /* Time when thread should wake up */
  };

/* If false (default), use round-robin scheduler.
   If true, use multi-level feedback queue scheduler.
   Controlled by kernel command-line option "-mlfqs". */
extern bool thread_mlfqs;

void thread_init (void);
void thread_start (void);

void thread_tick (void);
void thread_print_stats (void);

typedef void thread_func (void *aux);
tid_t thread_create (const char *name, int priority, thread_func *, void *);

void thread_block (void);
void thread_unblock (struct thread *);

struct thread *thread_current (void);
tid_t thread_tid (void);
const char *thread_name (void);

void thread_exit (void) NO_RETURN;
void thread_yield (void);

/* Per-thread and per-processor kernel statistics. */
struct thread_stats
  {
    long long idle_ticks;       /* # of timer ticks spent idle. */
    long long kernel_ticks;     /* # of timer ticks in kernel threads. */
    long long user_ticks;       /* # of timer ticks in user programs. */
  };

/* Thread functions for MLFQS */
int thread_get_nice (void);
void thread_set_nice (int new_nice);
int thread_get_recent_cpu (void);
int thread_get_load_avg (void);

/* Wakeup thread functions */
void timer_wakeup (void);
void wakeup_thread_init (void);

/* Don't touch. */
struct thread *thread_current (void);
tid_t thread_tid (void);
const char *thread_name (void);

void thread_exit (void) NO_RETURN;
void thread_yield (void);

/* Per-thread and per-processor kernel statistics. */
struct thread_stats
  {
    long long idle_ticks;       /* # of timer ticks spent idle. */
    long long kernel_ticks;     /* # of timer ticks in kernel threads. */
    long long user_ticks;       /* # of timer ticks in user programs. */
  };

/* If false (default), use round-robin scheduler.
   If true, use multi-level feedback queue scheduler.
   Controlled by kernel command-line option "-mlfqs". */
extern bool thread_mlfqs;

#endif /* threads/thread.h */
