#include "threads/thread.h"
#include <stddef.h>
#include <random.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "threads/flags.h"
#include "threads/interrupt.h"
#include "threads/intr-stubs.h"
#include "threads/palloc.h"
#include "threads/switch.h"
#include "threads/synch.h"
#include "threads/vaddr.h"
#include "devices/timer.h"
#include "threads/fixed-point.h"

/* Random value for struct thread's `magic' member.
   Used to detect stack overflow.  See the big comment at the top
   of thread.h for details. */
#define THREAD_MAGIC 0xcd6abf4b

/* List of processes in THREAD_READY state, that is, processes
   that are ready to run but not actually running. */
static struct list ready_list;

/* List of all processes.  Processes are added to this list
   when they are first scheduled and removed when they exit. */
static struct list all_list;

/* List of sleeping threads waiting for timer alarms. */
static struct list sleepers;

/* Idle thread. */
static struct thread *idle_thread;

/* Initial thread, the thread running init.c:main(). */
static struct thread *initial_thread;

/* Lock used by allocate_tid(). */
static struct lock tid_lock;

/* Thread destruction requests */
static struct list destruction_req;

/* Statistics. */
static long long idle_ticks;   /* # of timer ticks spent idle. */
static long long kernel_ticks; /* # of timer ticks in kernel threads. */
static long long user_ticks;   /* # of timer ticks in user programs. */

/* Scheduling. */
#define TIME_SLICE 4            /* # of timer ticks to give each thread. */
static unsigned thread_ticks;   /* # of timer ticks since last yield. */

/* If false (default), use round-robin scheduler.
   If true, use multi-level feedback queue scheduler.
   Controlled by kernel command-line option "-mlfqs". */
bool thread_mlfqs;

/* MLFQS specific variables */
#define NICE_DEFAULT 0
#define RECENT_CPU_DEFAULT 0
#define LOAD_AVG_DEFAULT 0

/* Fixed point arithmetic constants */
#define F (1 << 14)  /* 2^14 */

/* MLFQS ready queues - 64 queues for 64 priority levels */
static struct list mlfqs_ready_queues[64];

/* Load average (fixed point) */
static int load_avg;

/* Wakeup thread */
static struct thread *wakeup_thread;

/* Forward declarations */
static void kernel_thread (thread_func *, void *aux);
static void idle (void *aux UNUSED);
static struct thread *running_thread (void);
static struct thread *next_thread_to_run (void);
static void init_thread (struct thread *, const char *name, int priority);
static bool is_thread (struct thread *) UNUSED;
static void *alloc_frame (struct thread *, size_t size);
static void schedule (void);
static tid_t allocate_tid (void);
void thread_schedule_tail (struct thread *prev);

/* MLFQS function declarations */
void mlfqs_calculate_priority (struct thread *t);
void mlfqs_recalculate_priorities (void);
void mlfqs_recalculate_load_avg (void);
void mlfqs_recalculate_recent_cpu (void);
void wakeup_thread_func (void *aux);

/* Initializes the threading system by transforming the code
   that's currently running into a thread.  This can't work in
   general and it is possible in this case only because loader.S
   was careful to put the bottom of the stack at a page boundary.

   Also initializes the run queue and the tid lock.

   After calling this function, be sure to initialize the page
   allocator before trying to create any threads with
   thread_create().

   It is not safe to call thread_current() until this function
   finishes. */
void
thread_init (void)
{
  ASSERT (intr_get_level () == INTR_OFF);

  lock_init (&tid_lock);
  list_init (&ready_list);
  list_init (&all_list);
  list_init (&sleepers);
  list_init (&destruction_req);

  /* Initialize MLFQS ready queues */
  if (thread_mlfqs)
    {
      int i;
      for (i = 0; i < 64; i++)
        list_init (&mlfqs_ready_queues[i]);
      load_avg = LOAD_AVG_DEFAULT;
    }

  /* Set up a thread structure for the running thread. */
  initial_thread = running_thread ();
  init_thread (initial_thread, "main", PRI_DEFAULT);
  initial_thread->status = THREAD_RUNNING;
  initial_thread->tid = allocate_tid ();
  
  /* Initialize MLFQS fields */
  if (thread_mlfqs)
    {
      initial_thread->nice = NICE_DEFAULT;
      initial_thread->recent_cpu = RECENT_CPU_DEFAULT;
      mlfqs_calculate_priority (initial_thread);
    }
  
  initial_thread->wakeup_time = 0;
}

/* Starts preemptive thread scheduling by enabling interrupts.
   Also creates the idle thread. */
void
thread_start (void)
{
  /* Create the idle thread. */
  struct semaphore idle_started;
  sema_init (&idle_started, 0);
  thread_create ("idle", PRI_MIN, idle, &idle_started);

  /* Initialize wakeup thread for timer sleep */
  wakeup_thread_init ();

  /* Start preemptive thread scheduling. */
  intr_enable ();

  /* Wait for the idle thread to initialize idle_thread. */
  sema_down (&idle_started);
}

/* Called by the timer interrupt handler at each timer tick.
   Thus, this function runs in an external interrupt context. */
void
thread_tick (void)
{
  struct thread *t = thread_current ();

  /* Update statistics. */
  if (t == idle_thread)
    idle_ticks++;
#ifdef USERPROG
  else if (t->pagedir != NULL)
    user_ticks++;
#endif
  else
    kernel_ticks++;

  /* Enforce preemption. */
  if (++thread_ticks >= TIME_SLICE)
    intr_yield_on_return ();

  /* MLFQS specific updates */
  if (thread_mlfqs)
    {
      /* Increment recent_cpu for current thread */
      if (t != idle_thread)
        t->recent_cpu = add_fixed_point (t->recent_cpu, 1);

      /* Recalculate priorities every 4 ticks */
      if (thread_ticks % 4 == 0)
        {
          mlfqs_recalculate_priorities ();
          mlfqs_recalculate_load_avg ();
        }

      /* Wake up wakeup thread if needed */
      if (!list_empty (&sleepers))
        {
          struct list_elem *e = list_front (&sleepers);
          struct thread *sleeper = list_entry (e, struct thread, sleep_elem);
          if (sleeper->wakeup_time <= timer_ticks ())
            thread_unblock (wakeup_thread);
        }
    }
}

/* Prints thread statistics. */
void
thread_print_stats (void)
{
  printf ("Thread: %lld idle ticks, %lld kernel ticks, %lld user ticks\n",
          idle_ticks, kernel_ticks, user_ticks);
}

/* Creates a new kernel thread named NAME with the given initial
   PRIORITY, which executes FUNCTION passing AUX as the argument,
   and adds it to the ready queue.  Returns the thread identifier
   for the new thread, or TID_ERROR if creation fails.

   If thread_start() has been called, then the new thread may be
   scheduled before thread_create() returns.  It could even exit
   before thread_create() returns.  Contrariwise, the initial
   thread may be scheduled for the first time before thread_create()
   returns.  (See the discussion of thread_unblock() below.)

   The code provided sets the new thread's `priority' member to
   PRIORITY, but no actual priority scheduling is implemented.
   Priority scheduling is the goal of Problem 1-3. */
tid_t
thread_create (const char *name, int priority, thread_func *function, void *aux)
{
  struct thread *t;
  struct kernel_thread_frame *kf;
  struct switch_entry_frame *ef;
  struct switch_threads_frame *sf;
  tid_t tid;
  enum intr_level old_level;

  ASSERT (function != NULL);

  /* Allocate thread. */
  t = palloc_get_page (PAL_ZERO);
  if (t == NULL)
    return TID_ERROR;

  /* Initialize thread. */
  init_thread (t, name, priority);
  tid = t->tid = allocate_tid ();

  /* Prepare thread for first run by initializing its stack.
     Do this atomically so intermediate values for the 'stack'
     member cannot be observed. */
  old_level = intr_disable ();
  init_thread (t, name, priority);
  tid = t->tid = allocate_tid ();

  /* Stack frame for kernel_thread(). */
  kf = alloc_frame (t, sizeof *kf);
  kf->eip = NULL;
  kf->function = function;
  kf->aux = aux;

  /* Stack frame for switch_entry(). */
  ef = alloc_frame (t, sizeof *ef);
  ef->eip = (void (*) (void)) kernel_thread;

  /* Stack frame for switch_threads(). */
  sf = alloc_frame (t, sizeof *sf);
  sf->eip = switch_entry;
  sf->ebp = 0;

  /* Initialize MLFQS fields */
  if (thread_mlfqs)
    {
      t->nice = thread_current ()->nice;  /* Inherit from parent */
      t->recent_cpu = RECENT_CPU_DEFAULT;
      mlfqs_calculate_priority (t);
    }

  t->wakeup_time = 0;

  intr_set_level (old_level);

  /* Add to run queue. */
  thread_unblock (t);

  return tid;
}

/* Puts the current thread to sleep.  It will not be scheduled
   again until awoken by thread_unblock().

   This function must be called with interrupts turned off.  It
   is usually a better idea to use one of the synchronization
   primitives in synch.h. */
void
thread_block (void)
{
  ASSERT (!intr_context ());
  ASSERT (intr_get_level () == INTR_OFF);

  thread_current ()->status = THREAD_BLOCKED;
  schedule ();
}

/* Transitions a blocked thread T to the ready-to-run state.
   This is an error if T is not blocked.  (Use thread_yield() to
   make the running thread ready.)

   This function must be called with interrupts turned off.  It
   is usually a better idea to use one of the synchronization
   primitives in synch.h. */
void
thread_unblock (struct thread *t)
{
  enum intr_level old_level;

  ASSERT (is_thread (t));

  old_level = intr_disable ();
  ASSERT (t->status == THREAD_BLOCKED);
  
  if (thread_mlfqs)
    {
      /* Add to appropriate MLFQS queue */
      list_push_back (&mlfqs_ready_queues[t->priority], &t->elem);
    }
  else
    {
      /* Add to ready list with priority ordering */
      list_insert_ordered (&ready_list, &t->elem, thread_priority_less, NULL);
    }
  
  t->status = THREAD_READY;
  intr_set_level (old_level);
}

/* Returns the name of the running thread. */
const char *
thread_name (void)
{
  return thread_current ()->name;
}

/* Returns the running thread.
   This is running_thread() plus a couple of sanity checks.
   See the big comment at the top of thread.h for details. */
struct thread *
thread_current (void)
{
  return running_thread ();
}

/* Returns the running thread. */
struct thread *
running_thread (void)
{
  uint8_t *kpage;

  asm ("mov %%esp, %0" : "=g" (kpage));
  kpage -= pg_ofs (kpage);

  return (struct thread *) kpage;
}

/* Returns the running thread's tid. */
tid_t
thread_tid (void)
{
  return thread_current ()->tid;
}

/* Deschedules the current thread and destroys it.  Never
   returns to the caller. */
void
thread_exit (void)
{
  ASSERT (!intr_context ());

#ifdef USERPROG
  process_exit ();
#endif

  /* Remove thread from all threads list, set our status to dying,
     and schedule another process.  That process will destroy us
     when it calls thread_schedule_tail(). */
  intr_disable ();
  list_remove (&thread_current ()->allelem);
  thread_current ()->status = THREAD_DYING;
  schedule ();
  NOT_REACHED ();
}

/* Yields the CPU.  The current thread is not put to sleep and
   may be scheduled again immediately at the scheduler's whim. */
void
thread_yield (void)
{
  struct thread *cur = thread_current ();
  enum intr_level old_level;

  ASSERT (!intr_context ());

  old_level = intr_disable ();
  if (cur != idle_thread)
    {
      if (thread_mlfqs)
        {
          list_push_back (&mlfqs_ready_queues[cur->priority], &cur->elem);
        }
      else
        {
          list_insert_ordered (&ready_list, &cur->elem, thread_priority_less, NULL);
        }
    }
  cur->status = THREAD_READY;
  schedule ();
  intr_set_level (old_level);
}

/* Invoke function 'func' on all threads, passing along 'aux'.
   This function must be called with interrupts off. */
void
thread_foreach (thread_action_func *func, void *aux)
{
  struct list_elem *e;

  ASSERT (intr_get_level () == INTR_OFF);

  for (e = list_begin (&all_list); e != list_end (&all_list);
       e = list_next (e))
    {
      struct thread *t = list_entry (e, struct thread, allelem);
      func (t, aux);
    }
}

/* Sets the current thread's priority to NEW_PRIORITY. */
void
thread_set_priority (int new_priority)
{
  if (thread_mlfqs)
    return;  /* Priority is calculated automatically in MLFQS */

  thread_current ()->priority = new_priority;
  thread_yield ();
}

/* Returns the current thread's priority. */
int
thread_get_priority (void)
{
  return thread_current ()->priority;
}

/* Sets the current thread's nice value to NEW_NICE and recalculates
   the thread's priority based on the new value. */
void
thread_set_nice (int new_nice)
{
  struct thread *t = thread_current ();
  int old_priority = t->priority;

  ASSERT (new_nice >= -20 && new_nice <= 20);
  t->nice = new_nice;
  mlfqs_calculate_priority (t);

  if (t->priority != old_priority)
    thread_yield ();
}

/* Returns the current thread's nice value. */
int
thread_get_nice (void)
{
  return thread_current ()->nice;
}

/* Returns 100 times the current thread's recent_cpu value. */
int
thread_get_recent_cpu (void)
{
  return mult_fixed_point (thread_current ()->recent_cpu, 100);
}

/* Returns 100 times the system load average. */
int
thread_get_load_avg (void)
{
  return mult_fixed_point (load_avg, 100);
}

/* MLFQS helper functions */

/* Calculates priority for a thread using the MLFQS formula */
void
mlfqs_calculate_priority (struct thread *t)
{
  if (!thread_mlfqs)
    return;

  int priority = PRI_MAX - div_fixed_point (t->recent_cpu, 4) - (t->nice * 2);
  
  if (priority < PRI_MIN)
    priority = PRI_MIN;
  if (priority > PRI_MAX)
    priority = PRI_MAX;
    
  t->priority = priority;
}

/* Recalculates priorities for all threads */
void
mlfqs_recalculate_priorities (void)
{
  struct list_elem *e;
  
  for (e = list_begin (&all_list); e != list_end (&all_list); e = list_next (e))
    {
      struct thread *t = list_entry (e, struct thread, allelem);
      mlfqs_calculate_priority (t);
    }
}

/* Recalculates load average */
void
mlfqs_recalculate_load_avg (void)
{
  int ready_threads = 0;
  struct list_elem *e;
  
  /* Count ready threads */
  for (e = list_begin (&all_list); e != list_end (&all_list); e = list_next (e))
    {
      struct thread *t = list_entry (e, struct thread, allelem);
      if (t->status == THREAD_READY)
        ready_threads++;
    }
  
  /* Calculate load average using exponentially weighted moving average */
  int load_avg_numerator = mult_fixed_point (load_avg, 59);
  int load_avg_denominator = add_fixed_point (load_avg_numerator, ready_threads);
  load_avg = div_fixed_point (load_avg_denominator, 60);
}

/* Recalculates recent_cpu for all threads */
void
mlfqs_recalculate_recent_cpu (void)
{
  struct list_elem *e;
  
  for (e = list_begin (&all_list); e != list_end (&all_list); e = list_next (e))
    {
      struct thread *t = list_entry (e, struct thread, allelem);
      int recent_cpu_numerator = mult_fixed_point (mult_fixed_point (load_avg, 2), t->recent_cpu);
      int recent_cpu_denominator = add_fixed_point (mult_fixed_point (load_avg, 2), 1);
      t->recent_cpu = add_fixed_point (div_fixed_point (recent_cpu_numerator, recent_cpu_denominator), t->nice);
    }
}

/* Wakeup thread implementation */

/* Initializes the wakeup thread */
void
wakeup_thread_init (void)
{
  wakeup_thread = thread_create ("wakeup", PRI_MAX, wakeup_thread_func, NULL);
  if (wakeup_thread != NULL)
    thread_block ();
}

/* Wakeup thread function */
void
wakeup_thread_func (void *aux UNUSED)
{
  while (true)
    {
      timer_wakeup ();
      thread_block ();
    }
}

/* Wakes up threads whose wakeup time has arrived */
void
timer_wakeup (void)
{
  int64_t current_time = timer_ticks ();
  struct list_elem *e = list_begin (&sleepers);
  
  while (e != list_end (&sleepers))
    {
      struct thread *t = list_entry (e, struct thread, sleep_elem);
      struct list_elem *next = list_next (e);
      
      if (t->wakeup_time <= current_time)
        {
          list_remove (e);
          thread_unblock (t);
        }
      else
        {
          break;  /* List is sorted by wakeup time */
        }
      
      e = next;
    }
}

/* Helper functions */

/* Returns true if T appears to point to a valid thread. */
static bool
is_thread (struct thread *t)
{
  return t != NULL && t->magic == THREAD_MAGIC;
}

/* Does basic initialization of T as a blocked thread named
   NAME. */
static void
init_thread (struct thread *t, const char *name, int priority)
{
  enum intr_level old_level;

  ASSERT (t != NULL);
  ASSERT (PRI_MIN <= priority && priority <= PRI_MAX);
  ASSERT (name != NULL);

  memset (t, 0, sizeof *t);
  t->status = THREAD_BLOCKED;
  strlcpy (t->name, name, sizeof t->name);
  t->stack = (uint8_t *) t + PGSIZE;
  t->priority = priority;
  t->magic = THREAD_MAGIC;

  old_level = intr_disable ();
  list_push_back (&all_list, &t->allelem);
  intr_set_level (old_level);
}

/* Allocates a SIZE-byte frame at the top of thread T's stack and
   returns a pointer to the frame's base. */
static void *
alloc_frame (struct thread *t, size_t size)
{
  /* Stack data is always allocated in word-size units. */
  ASSERT (is_thread (t));
  ASSERT (size % sizeof (uint32_t) == 0);

  t->stack -= size;
  return t->stack;
}

/* Chooses and returns the next thread to be scheduled.  Should
   return a thread from the run queue, unless the run queue is
   empty.  (If the running thread can continue running, then it
   will be in the run queue.)  If the run queue is empty, return
   idle_thread. */
static struct thread *
next_thread_to_run (void)
{
  if (thread_mlfqs)
    {
      /* MLFQS: find highest priority non-empty queue */
      int i;
      for (i = PRI_MAX; i >= PRI_MIN; i--)
        {
          if (!list_empty (&mlfqs_ready_queues[i]))
            return list_entry (list_pop_front (&mlfqs_ready_queues[i]), struct thread, elem);
        }
      return idle_thread;
    }
  else
    {
      if (list_empty (&ready_list))
        return idle_thread;
      else
        return list_entry (list_pop_front (&ready_list), struct thread, elem);
    }
}

/* Completes a thread switch by activating the new thread's page
   tables, and, if the previous thread is dying, destroying it.

   At this function's invocation, we just switched from thread
   PREV, the new thread is already running, and interrupts are
   still disabled.  This function is normally invoked by
   thread_schedule() as its final action before returning, but
   the first time a thread is scheduled it is called by
   switch_entry() (see switch.S).

   It's not safe to call printf() until the thread switch is
   complete.  In practice that means that printf()s should be
   added at the end of the function.

   After this function and its caller returns, the thread switch
   is complete. */
void
thread_schedule_tail (struct thread *prev)
{
  struct thread *cur = running_thread ();
  ASSERT (intr_get_level () == INTR_OFF);

  /* Mark us as running. */
  cur->status = THREAD_RUNNING;

  /* Start new time slice. */
  thread_ticks = 0;

#ifdef USERPROG
  /* Activate the new address space. */
  process_activate ();
#endif

  /* If the thread we switched from is dying, destroy its struct
     thread.  This must happen late so that thread_exit() doesn't
     pull out the rug under itself.  (We don't free
     initial_thread because its memory was not obtained via
     palloc().) */
  if (prev != NULL && prev->status == THREAD_DYING && prev != initial_thread)
    {
      ASSERT (prev != cur);
      palloc_free_page (prev);
    }
}

/* Schedules a new process.  At entry, interrupts must be off and
   the running process's state must have been changed from
   running to some other state.  This function finds another
   thread to run and switches to it.

   It's not safe to call printf() until after thread_schedule_tail()
   has completed. */
static void
schedule (void)
{
  struct thread *cur = running_thread ();
  struct thread *next = next_thread_to_run ();
  struct thread *prev = NULL;

  ASSERT (intr_get_level () == INTR_OFF);
  ASSERT (cur->status != THREAD_RUNNING);
  ASSERT (is_thread (cur));

  if (cur != next)
    prev = cur;
  cur->status = THREAD_RUNNING;

  thread_schedule_tail (prev);
}

/* Returns a tid to use for a new thread. */
static tid_t
allocate_tid (void)
{
  static tid_t next_tid = 1;
  tid_t tid;

  lock_acquire (&tid_lock);
  tid = next_tid++;
  lock_release (&tid_lock);

  return tid;
}

/* Offset of `stack' member within `struct thread'.
   Used by switch.S, which can't figure it out on its own. */
uint32_t thread_stack_ofs = offsetof (struct thread, stack);

/* Stub implementations for missing functions */

/* Page allocator stubs */
void palloc_init (size_t user_page_limit) {
  /* Stub implementation */
}

void *palloc_get_page (enum palloc_flags flags) {
  /* Stub implementation - allocate a page */
  return malloc(PGSIZE);
}

void palloc_free_page (void *page) {
  /* Stub implementation */
  free(page);
}

/* Interrupt stubs */
enum intr_level intr_get_level (void) {
  /* Stub implementation */
  return INTR_ON;
}

enum intr_level intr_set_level (enum intr_level level) {
  /* Stub implementation */
  return level;
}

enum intr_level intr_enable (void) {
  /* Stub implementation */
  return INTR_ON;
}

enum intr_level intr_disable (void) {
  /* Stub implementation */
  return INTR_OFF;
}

bool intr_context (void) {
  /* Stub implementation */
  return false;
}

void intr_yield_on_return (void) {
  /* Stub implementation */
}

/* Timer stubs */
int64_t timer_ticks (void) {
  /* Stub implementation */
  static int64_t ticks = 0;
  return ++ticks;
}

/* PIT stubs */
void pit_configure_channel (int channel, int mode, int frequency) {
  /* Stub implementation */
}

/* Process stubs */
#ifdef USERPROG
void process_exit (void) {
  /* Stub implementation */
}

void process_activate (void) {
  /* Stub implementation */
}
#endif

/* Kernel thread function */
static void
kernel_thread (thread_func *function, void *aux)
{
  ASSERT (function != NULL);

  intr_enable ();       /* The scheduler runs with interrupts off. */
  function (aux);       /* Execute the thread function. */
  thread_exit ();       /* If function() returns, kill the thread. */
}

/* Idle thread function */
static void
idle (void *aux UNUSED)
{
  struct semaphore *idle_started = aux;
  sema_up (idle_started);
  
  for (;;)
    {
      /* Let someone else run. */
      intr_disable ();
      thread_block ();
      
      /* Re-enable interrupts and wait for the next one.
         The `sti' instruction disables interrupts until the
         next instruction, so these two instructions are
         executed atomically.  This atomicity is important;
         otherwise, an interrupt could be handled between
         re-enabling interrupts and waiting for the next
         one to occur, wasting as much as one clock tick worth of
         time.
         See [IA32-v2a] "HLT", [IA32-v2b] "STI", and [IA32-v3a]
         7.11.1 "HLT Instruction". */
      asm volatile ("sti; hlt" : : : "memory");
    }
}
