#ifndef LIB_DEBUG_H
#define LIB_DEBUG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Debugging. */
void debug_backtrace(void);
void debug_backtrace_all(void);

/* Assertions. */
#define ASSERT(CONDITION)                                       \
  if (CONDITION) { } else {                                     \
    PANIC("assertion `%s' failed.", #CONDITION);               \
  }

#define NOT_REACHED() PANIC("executed an unreachable statement");

/* Panic. */
#define PANIC(...) debug_panic(__FILE__, __LINE__, __func__, __VA_ARGS__)

void debug_panic(const char *, int, const char *, const char *, ...)
  __attribute__((noreturn));

/* Unused attribute. */
#define UNUSED __attribute__((unused))

/* No return attribute. */
#define NO_RETURN __attribute__((noreturn))

#endif /* lib/debug.h */

