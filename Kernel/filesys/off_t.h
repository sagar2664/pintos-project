#ifndef FILESYS_OFF_T_H
#define FILESYS_OFF_T_H

#include <stdint.h>

/* File offset type. */
typedef int32_t off_t;

/* Maximum length of a file name (a single path component).
   This is the traditional UNIX maximum length.
   After directories are implemented, this maximum length may be
   retained, but much longer full path names must be allowed. */
#define NAME_MAX 14

/* Maximum length of a full path name. */
#define PATH_MAX 256

/* Maximum length of a directory entry name. */
#define READDIR_MAX_LEN 14

#endif /* filesys/off_t.h */

