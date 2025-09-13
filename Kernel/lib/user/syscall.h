#ifndef LIB_USER_SYSCALL_H
#define LIB_USER_SYSCALL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Process identifier type. */
typedef int pid_t;

/* System call numbers. */
#define SYS_HALT    0
#define SYS_EXIT    1
#define SYS_EXEC    2
#define SYS_WAIT    3
#define SYS_CREATE  4
#define SYS_REMOVE  5
#define SYS_OPEN    6
#define SYS_FILESIZE 7
#define SYS_READ    8
#define SYS_WRITE   9
#define SYS_SEEK    10
#define SYS_TELL    11
#define SYS_CLOSE   12

/* System call interface. */
void halt(void);
void exit(int status);
pid_t exec(const char *file);
int wait(pid_t pid);
bool create(const char *file, unsigned initial_size);
bool remove(const char *file);
int open(const char *file);
int filesize(int fd);
int read(int fd, void *buffer, unsigned size);
int write(int fd, const void *buffer, unsigned size);
void seek(int fd, unsigned position);
unsigned tell(int fd);
void close(int fd);

#endif /* lib/user/syscall.h */

