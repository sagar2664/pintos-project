#ifndef LIB_STDLIB_H
#define LIB_STDLIB_H

#include <stddef.h>

/* Standard library functions. */
void *malloc(size_t);
void *calloc(size_t, size_t);
void *realloc(void *, size_t);
void free(void *);

long strtol(const char *, char **, int);
unsigned long strtoul(const char *, char **, int);

void abort(void) NO_RETURN;
void exit(int) NO_RETURN;

#endif /* lib/stdlib.h */

