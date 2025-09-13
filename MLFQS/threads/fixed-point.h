#ifndef THREADS_FIXED_POINT_H
#define THREADS_FIXED_POINT_H

/* Fixed point arithmetic implementation for MLFQS */

/* Fixed point format: 17.14 (17 integer bits, 14 fractional bits) */
#define F (1 << 14)

/* Convert integer to fixed point */
#define int_to_fixed_point(n) ((n) * F)

/* Convert fixed point to integer (rounding to nearest) */
#define fixed_point_to_int(x) ((x) >= 0 ? ((x) + F / 2) / F : ((x) - F / 2) / F)

/* Convert fixed point to integer (truncating) */
#define fixed_point_to_int_trunc(x) ((x) / F)

/* Add two fixed point numbers */
#define add_fixed_point(x, y) ((x) + (y))

/* Subtract two fixed point numbers */
#define sub_fixed_point(x, y) ((x) - (y))

/* Add fixed point and integer */
#define add_fixed_point_int(x, n) ((x) + (n) * F)

/* Subtract integer from fixed point */
#define sub_fixed_point_int(x, n) ((x) - (n) * F)

/* Multiply two fixed point numbers */
#define mult_fixed_point(x, y) (((int64_t) (x)) * (y) / F)

/* Multiply fixed point by integer */
#define mult_fixed_point_int(x, n) ((x) * (n))

/* Divide two fixed point numbers */
#define div_fixed_point(x, y) (((int64_t) (x)) * F / (y))

/* Divide fixed point by integer */
#define div_fixed_point_int(x, n) ((x) / (n))

#endif /* threads/fixed-point.h */
