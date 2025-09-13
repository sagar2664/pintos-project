#ifndef TESTS_TEST_H
#define TESTS_TEST_H

#include <stdint.h>

/* Test framework for MLFQS implementation */

/* Test result codes */
#define TEST_PASS 0
#define TEST_FAIL 1

/* Test function type */
typedef int (*test_func_t)(void);

/* Test structure */
struct test_case {
    const char *name;
    test_func_t func;
    int expected_result;
};

/* Test macros */
#define TEST_ASSERT(condition) \
    do { \
        if (!(condition)) { \
            printf("TEST FAILED: %s at line %d\n", #condition, __LINE__); \
            return TEST_FAIL; \
        } \
    } while (0)

#define TEST_PASS() \
    do { \
        printf("TEST PASSED\n"); \
        return TEST_PASS; \
    } while (0)

/* Test runner */
int run_tests(struct test_case *tests, int num_tests);

#endif /* tests/test.h */
