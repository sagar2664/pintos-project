#ifndef LIB_STDDEF_H
#define LIB_STDDEF_H

#include <stdint.h>

/* Types. */
typedef int ptrdiff_t;
typedef unsigned int size_t;
typedef int ssize_t;

/* Constants. */
#define NULL ((void *) 0)
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *) 0)->MEMBER)

#endif /* lib/stddef.h */
