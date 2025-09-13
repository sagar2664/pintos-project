#ifndef THREADS_SWITCH_H
#define THREADS_SWITCH_H

/* Thread switching. */
struct switch_threads_frame 
  {
    uint32_t edi;       /*  0: Saved %edi. */
    uint32_t esi;       /*  4: Saved %esi. */
    uint32_t ebp;       /*  8: Saved %ebp. */
    uint32_t ebx;       /* 12: Saved %ebx. */
    void (*eip) (void); /* 16: Return address. */
  };

struct switch_entry_frame
  {
    void (*eip) (void);
  };

void switch_entry (void);
void switch_threads (struct switch_entry_frame **, struct switch_entry_frame *);

/* Stack frame for kernel_thread(). */
struct kernel_thread_frame 
  {
    void *eip;          /* Return address. */
    thread_func *function; /* Function to call. */
    void *aux;          /* Auxiliary data for function. */
  };

#endif /* threads/switch.h */
