#ifndef LIB_USER_INTRINSIC_H
#define LIB_USER_INTRINSIC_H

#include <stdint.h>

/* x86-64 intrinsic functions for user programs. */

/* Segment selectors. */
#define SEL_UCSEG 0x1b    /* User code segment. */
#define SEL_UDSEG 0x23    /* User data segment. */

/* EFLAGS register. */
#define FLAG_IF 0x00000200  /* Interrupt Flag. */
#define FLAG_MBS 0x00000002 /* Must Be Set. */

#endif /* lib/user/intrinsic.h */

