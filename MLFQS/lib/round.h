#ifndef LIB_ROUND_H
#define LIB_ROUND_H

#include <stdint.h>

/* Yields the minimum of A and B. */
#define MIN(A, B) ((A) < (B) ? (A) : (B))

/* Yields the maximum of A and B. */
#define MAX(A, B) ((A) > (B) ? (A) : (B))

/* Yields A rounded up to the nearest multiple of B. */
#define ROUND_UP(A, B) \
        (((A) + (B) - 1) / (B) * (B))

/* Yields A rounded down to the nearest multiple of B. */
#define ROUND_DOWN(A, B) \
        ((A) / (B) * (B))

/* Yields A divided by B, rounded up. */
#define DIV_ROUND_UP(A, B) \
        (((A) + (B) - 1) / (B))

/* Yields A divided by B, rounded to nearest. */
#define DIV_ROUND_NEAREST(A, B) \
        (((A) + (B) / 2) / (B))

#endif /* lib/round.h */
