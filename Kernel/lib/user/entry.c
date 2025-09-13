/* entry.c - User program entry point for PintOS */

#include <syscall-nr.h>
#include <syscall.h>
#include <intrinsic.h>

/* The main function for user programs. */
int
main(int argc, char *argv[]);

/* This is the entry point for user programs.

   This function is called by the PintOS kernel when a user program
   is loaded.  It sets up the user stack and calls main().

   The argc and argv parameters are set up by the kernel's argument
   passing code. */
void
_start(int argc, char *argv[])
{
  exit(main(argc, argv));
}

/* PintOS system call interface.  See the PintOS documentation for
   what system calls do and what their parameters are. */

void
halt(void)
{
  syscall0(SYS_HALT);
}

void
exit(int status)
{
  syscall1(SYS_EXIT, status);
}

pid_t
exec(const char *file)
{
  return (pid_t) syscall1(SYS_EXEC, file);
}

int
wait(pid_t pid)
{
  return syscall1(SYS_WAIT, pid);
}

bool
create(const char *file, unsigned initial_size)
{
  return syscall2(SYS_CREATE, file, initial_size);
}

bool
remove(const char *file)
{
  return syscall1(SYS_REMOVE, file);
}

int
open(const char *file)
{
  return syscall1(SYS_OPEN, file);
}

int
filesize(int fd)
{
  return syscall1(SYS_FILESIZE, fd);
}

int
read(int fd, void *buffer, unsigned size)
{
  return syscall3(SYS_READ, fd, buffer, size);
}

int
write(int fd, const void *buffer, unsigned size)
{
  return syscall3(SYS_WRITE, fd, buffer, size);
}

void
seek(int fd, unsigned position)
{
  syscall2(SYS_SEEK, fd, position);
}

unsigned
tell(int fd)
{
  return syscall1(SYS_TELL, fd);
}

void
close(int fd)
{
  syscall1(SYS_CLOSE, fd);
}

/* System call interface.  These are the actual system call functions
   that user programs call.  They are thin wrappers around the
   syscallN() macros, which are defined in syscall.h. */

#define syscall0(NUMBER) (syscall(NUMBER))
#define syscall1(NUMBER, ARG0) (syscall(NUMBER, ARG0))
#define syscall2(NUMBER, ARG0, ARG1) (syscall(NUMBER, ARG0, ARG1))
#define syscall3(NUMBER, ARG0, ARG1, ARG2) (syscall(NUMBER, ARG0, ARG1, ARG2))

/* The actual system call function.  This is a generic function that
   can handle system calls with 0 to 3 arguments. */
static inline int
syscall(int syscall_number, ...)
{
  int result;
  asm volatile("int $0x30" : "=a" (result) : "a" (syscall_number) : "memory");
  return result;
}

