#ifndef LIB_STDIO_H
#define LIB_STDIO_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

/* Standard functions. */
int printf (const char *, ...);
int snprintf (char *, size_t, const char *, ...);
int vprintf (const char *, va_list);
int vsnprintf (char *, size_t, const char *, va_list);

/* Nonstandard functions. */
void putbuf (const char *, size_t);

#endif /* lib/stdio.h */
