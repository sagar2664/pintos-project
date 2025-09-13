#ifndef FILESYS_FILE_H
#define FILESYS_FILE_H

#include "filesys/off_t.h"
#include <stdbool.h>
#include <stddef.h>

struct inode;

/* Opening and closing files. */
struct file *file_open(struct inode *);
struct file *file_reopen(struct file *);
void file_close(struct file *);
struct file *file_duplicate(struct file *file);

/* Basic file operations. */
off_t file_read(struct file *, void *buffer, off_t size);
off_t file_write(struct file *, const void *buffer, off_t size);
void file_seek(struct file *, off_t);
off_t file_tell(struct file *);
off_t file_length(struct file *);

/* File attributes. */
bool file_is_dir(struct file *);
bool file_readdir(struct file *, char name[READDIR_MAX_LEN + 1]);

#endif /* filesys/file.h */

