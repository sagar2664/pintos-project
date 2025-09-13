/* syscall.c - System call implementation for PintOS */

#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/init.h"
#include "threads/vaddr.h"
#include "threads/palloc.h"
#include "threads/mmu.h"
#include "devices/shutdown.h"
#include "devices/input.h"
#include "filesys/filesys.h"
#include "filesys/file.h"
#include "threads/synch.h"
#include "lib/string.h"
#include "lib/stdlib.h"
#include "lib/stdio.h"

/* System call handler */
static void syscall_handler(struct intr_frame *);

/* System call functions */
static void sys_halt(void);
static void sys_exit(int status);
static int sys_exec(const char *cmd_line);
static int sys_wait(tid_t pid);
static bool sys_create(const char *file, unsigned initial_size);
static bool sys_remove(const char *file);
static int sys_open(const char *file);
static int sys_filesize(int fd);
static int sys_read(int fd, void *buffer, unsigned size);
static int sys_write(int fd, const void *buffer, unsigned size);
static void sys_seek(int fd, unsigned position);
static unsigned sys_tell(int fd);
static void sys_close(int fd);

/* Helper functions */
static bool is_valid_ptr(const void *ptr);
static bool is_valid_string(const char *str);
static int get_user(const uint8_t *uaddr);
static bool put_user(uint8_t *udst, uint8_t byte);

/* File descriptor table */
#define MAX_FD 64
static struct file *fd_table[MAX_FD];
static int next_fd = 2; /* 0: stdin, 1: stdout, 2: stderr */

/* Lock for file system operations */
static struct lock filesys_lock;

void
syscall_init(void)
{
	intr_register_int(0x30, 3, INTR_ON, syscall_handler, "syscall");
	lock_init(&filesys_lock);
	
	/* Initialize file descriptor table */
	for (int i = 0; i < MAX_FD; i++) {
		fd_table[i] = NULL;
	}
}

static void
syscall_handler(struct intr_frame *f)
{
	/* Get system call number from user stack */
	int syscall_num = f->R.rax;
	
	/* Validate system call number */
	if (syscall_num < 0 || syscall_num >= SYS_MAX) {
		thread_exit();
		return;
	}
	
	/* Dispatch to appropriate system call handler */
	switch (syscall_num) {
		case SYS_HALT:
			sys_halt();
			break;
		case SYS_EXIT:
			sys_exit(f->R.rdi);
			break;
		case SYS_EXEC:
			f->R.rax = sys_exec((const char *)f->R.rdi);
			break;
		case SYS_WAIT:
			f->R.rax = sys_wait(f->R.rdi);
			break;
		case SYS_CREATE:
			f->R.rax = sys_create((const char *)f->R.rdi, f->R.rsi);
			break;
		case SYS_REMOVE:
			f->R.rax = sys_remove((const char *)f->R.rdi);
			break;
		case SYS_OPEN:
			f->R.rax = sys_open((const char *)f->R.rdi);
			break;
		case SYS_FILESIZE:
			f->R.rax = sys_filesize(f->R.rdi);
			break;
		case SYS_READ:
			f->R.rax = sys_read(f->R.rdi, (void *)f->R.rsi, f->R.rdx);
			break;
		case SYS_WRITE:
			f->R.rax = sys_write(f->R.rdi, (const void *)f->R.rsi, f->R.rdx);
			break;
		case SYS_SEEK:
			sys_seek(f->R.rdi, f->R.rsi);
			break;
		case SYS_TELL:
			f->R.rax = sys_tell(f->R.rdi);
			break;
		case SYS_CLOSE:
			sys_close(f->R.rdi);
			break;
		default:
			thread_exit();
			break;
	}
}

static void
sys_halt(void)
{
	shutdown_power_off();
}

static void
sys_exit(int status)
{
	struct thread *cur = thread_current();
	cur->exit_status = status;
	printf("%s: exit(%d)\n", cur->name, status);
	thread_exit();
}

static int
sys_exec(const char *cmd_line)
{
	if (!is_valid_string(cmd_line)) {
		thread_exit();
		return -1;
	}
	
	/* For now, just return -1 (not implemented) */
	return -1;
}

static int
sys_wait(tid_t pid)
{
	/* For now, just return -1 (not implemented) */
	return -1;
}

static bool
sys_create(const char *file, unsigned initial_size)
{
	if (!is_valid_string(file)) {
		thread_exit();
		return false;
	}
	
	lock_acquire(&filesys_lock);
	bool success = filesys_create(file, initial_size);
	lock_release(&filesys_lock);
	
	return success;
}

static bool
sys_remove(const char *file)
{
	if (!is_valid_string(file)) {
		thread_exit();
		return false;
	}
	
	lock_acquire(&filesys_lock);
	bool success = filesys_remove(file);
	lock_release(&filesys_lock);
	
	return success;
}

static int
sys_open(const char *file)
{
	if (!is_valid_string(file)) {
		thread_exit();
		return -1;
	}
	
	lock_acquire(&filesys_lock);
	struct file *f = filesys_open(file);
	lock_release(&filesys_lock);
	
	if (f == NULL) {
		return -1;
	}
	
	/* Find available file descriptor */
	for (int i = 0; i < MAX_FD; i++) {
		if (fd_table[i] == NULL) {
			fd_table[i] = f;
			return i;
		}
	}
	
	/* No available file descriptor */
	file_close(f);
	return -1;
}

static int
sys_filesize(int fd)
{
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return -1;
	}
	
	return file_length(fd_table[fd]);
}

static int
sys_read(int fd, void *buffer, unsigned size)
{
	if (!is_valid_ptr(buffer)) {
		thread_exit();
		return -1;
	}
	
	if (fd == 0) { /* stdin */
		/* Read from keyboard */
		unsigned i;
		for (i = 0; i < size; i++) {
			if (!put_user((uint8_t *)buffer + i, input_getc())) {
				thread_exit();
				return -1;
			}
		}
		return i;
	}
	
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return -1;
	}
	
	return file_read(fd_table[fd], buffer, size);
}

static int
sys_write(int fd, const void *buffer, unsigned size)
{
	if (!is_valid_ptr(buffer)) {
		thread_exit();
		return -1;
	}
	
	if (fd == 1) { /* stdout */
		/* Write to console */
		putbuf(buffer, size);
		return size;
	}
	
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return -1;
	}
	
	return file_write(fd_table[fd], buffer, size);
}

static void
sys_seek(int fd, unsigned position)
{
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return;
	}
	
	file_seek(fd_table[fd], position);
}

static unsigned
sys_tell(int fd)
{
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return -1;
	}
	
	return file_tell(fd_table[fd]);
}

static void
sys_close(int fd)
{
	if (fd < 0 || fd >= MAX_FD || fd_table[fd] == NULL) {
		return;
	}
	
	file_close(fd_table[fd]);
	fd_table[fd] = NULL;
}

/* Helper functions */

static bool
is_valid_ptr(const void *ptr)
{
	return ptr != NULL && is_user_vaddr(ptr);
}

static bool
is_valid_string(const char *str)
{
	if (!is_valid_ptr(str)) {
		return false;
	}
	
	/* Check if string is null-terminated and within user space */
	for (const char *p = str; ; p++) {
		if (!is_user_vaddr(p)) {
			return false;
		}
		if (get_user((const uint8_t *)p) == '\0') {
			return true;
		}
	}
}

static int
get_user(const uint8_t *uaddr)
{
	int result;
	asm("movl %1, %0" : "=a" (result) : "m" (*uaddr));
	return result;
}

static bool
put_user(uint8_t *udst, uint8_t byte)
{
	int error_code;
	asm("movb %b2, %0; movl $0, %1"
		: "=m" (*udst), "=&a" (error_code)
		: "q" (byte));
	return error_code != -1;
}

