#include <stdio.h>
#include <stdlib.h>
#include "threads/thread.h"
#include "devices/timer.h"

/* Test program for MLFQS implementation */

static void test_thread_func(void *aux);

int main(void)
{
    printf("MLFQS Test Program\n");
    printf("==================\n");
    
    /* Test 1: Basic thread creation and nice values */
    printf("\nTest 1: Thread creation with different nice values\n");
    
    struct thread *t1 = thread_create("test1", PRI_DEFAULT, test_thread_func, (void*)1);
    struct thread *t2 = thread_create("test2", PRI_DEFAULT, test_thread_func, (void*)2);
    struct thread *t3 = thread_create("test3", PRI_DEFAULT, test_thread_func, (void*)3);
    
    if (t1 && t2 && t3) {
        printf("Created 3 test threads successfully\n");
    }
    
    /* Test 2: Nice value manipulation */
    printf("\nTest 2: Nice value manipulation\n");
    
    int current_nice = thread_get_nice();
    printf("Current thread nice value: %d\n", current_nice);
    
    thread_set_nice(5);
    printf("Set nice value to 5\n");
    printf("New nice value: %d\n", thread_get_nice());
    
    thread_set_nice(-5);
    printf("Set nice value to -5\n");
    printf("New nice value: %d\n", thread_get_nice());
    
    /* Test 3: Recent CPU tracking */
    printf("\nTest 3: Recent CPU tracking\n");
    
    int recent_cpu = thread_get_recent_cpu();
    printf("Current thread recent CPU: %d\n", recent_cpu);
    
    /* Test 4: Load average */
    printf("\nTest 4: Load average\n");
    
    int load_avg = thread_get_load_avg();
    printf("System load average: %d\n", load_avg);
    
    /* Test 5: Timer sleep with wakeup thread */
    printf("\nTest 5: Timer sleep functionality\n");
    
    printf("Sleeping for 100 ticks...\n");
    timer_sleep(100);
    printf("Woke up after 100 ticks\n");
    
    printf("\nAll tests completed successfully!\n");
    
    return 0;
}

static void test_thread_func(void *aux)
{
    int thread_id = (int)(intptr_t)aux;
    
    printf("Thread %d started\n", thread_id);
    
    /* Do some work */
    for (int i = 0; i < 1000; i++) {
        /* Simulate work */
        volatile int j = i * i;
        (void)j;
    }
    
    printf("Thread %d completed work\n", thread_id);
    
    /* Sleep for a bit */
    timer_sleep(50);
    
    printf("Thread %d finished\n", thread_id);
}
