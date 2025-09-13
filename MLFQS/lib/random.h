#ifndef LIB_RANDOM_H
#define LIB_RANDOM_H

#include <stdint.h>

void random_init (unsigned seed);
void random_bytes (void *, size_t);
uint32_t random_ulong (void);

#endif /* lib/random.h */
