#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H

#include <stdbool.h>
#include <debug.h>
#include <stddef.h>
#include <threads/thread.h>

/* Process identifier type.
   You can redefine this to whatever type you like. */
typedef int pid_t;

void syscall_init(void);

#endif /* userprog/syscall.h */

