#ifndef FILESYS_FSUTIL_H
#define FILESYS_FSUTIL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* File system utility functions. */
void fsutil_ls(void);
void fsutil_cat(const char *file);
void fsutil_rm(const char *file);
void fsutil_touch(const char *file);

#endif /* filesys/fsutil.h */