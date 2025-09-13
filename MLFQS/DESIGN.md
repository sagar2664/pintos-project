# PintOS MLFQS Implementation Design Document

## Group Information
- **Group Number**: [Your Group Number]
- **Assignment**: Assignment 4 - Multilevel Feedback Queue Scheduling (MLFQS)
- **Date**: February 2021

## Overview

This document describes the implementation of a multilevel feedback queue scheduler (MLFQS) in PintOS, including both the wakeup thread system and the MLFQS scheduler itself.

## Part 1: Wakeup Thread Implementation (30 marks)

### Problem Statement
The wakeup thread system was implemented to efficiently manage sleeping threads without busy waiting. The wakeup thread unblocks threads whose wakeup time has arrived.

### Solution Design

#### Data Structures
- **sleepers list**: A sorted list of threads waiting for timer alarms, ordered by wakeup time
- **wakeup_thread**: A high-priority managerial thread that handles thread wakeups

#### Key Functions
1. **wakeup_thread_init()**: Initializes the wakeup thread with maximum priority
2. **wakeup_thread_func()**: Main loop that waits for wakeup events and processes them
3. **timer_wakeup()**: Unblocks threads whose wakeup time has arrived
4. **timer_sleep()**: Modified to add threads to the sleepers list instead of busy waiting

#### Implementation Details
- The wakeup thread runs at PRI_MAX priority to ensure it's non-preemptive
- Threads are inserted into the sleepers list in sorted order by wakeup time
- The wakeup thread is unblocked by thread_tick() when threads need to be woken up
- No interrupts need to be disabled during wakeup operations due to the high priority

### Testing Strategy
- Test with multiple threads sleeping for different durations
- Verify that threads wake up at the correct time
- Ensure no busy waiting occurs

## Part 2: MLFQS Implementation (70 marks)

### Problem Statement
Implement a multilevel feedback queue scheduler that dynamically adjusts thread priorities based on CPU usage and nice values.

### Solution Design

#### Data Structures
- **mlfqs_ready_queues[64]**: Array of 64 ready queues, one for each priority level (0-63)
- **load_avg**: Global load average (fixed point)
- **nice**: Per-thread nice value (-20 to +20)
- **recent_cpu**: Per-thread recent CPU usage (fixed point)

#### Key Functions

##### Nice Value Management
1. **thread_get_nice()**: Returns current thread's nice value
2. **thread_set_nice()**: Sets nice value and recalculates priority, yields if necessary

##### Recent CPU Calculation
3. **thread_get_recent_cpu()**: Returns 100 times the recent_cpu value
4. **mlfqs_recalculate_recent_cpu()**: Updates recent_cpu for all threads using exponentially weighted moving average

##### Priority Calculation
5. **mlfqs_calculate_priority()**: Calculates priority using formula:
   ```
   priority = PRI_MAX - (recent_cpu / 4) - (nice * 2)
   ```
6. **mlfqs_recalculate_priorities()**: Recalculates priorities for all threads

##### Load Average
7. **mlfqs_recalculate_load_avg()**: Updates system load average
8. **thread_get_load_avg()**: Returns 100 times the load average

#### Fixed Point Arithmetic
- Implemented in `threads/fixed-point.h`
- Uses 17.14 format (17 integer bits, 14 fractional bits)
- Provides macros for all necessary operations

#### Scheduling Algorithm
- **next_thread_to_run()**: Modified to select from highest priority non-empty queue
- **thread_unblock()**: Modified to add threads to appropriate MLFQS queue
- **thread_yield()**: Modified to use MLFQS queues when enabled

#### Update Schedule
- **Every tick**: Increment recent_cpu for current thread
- **Every 4 ticks**: Recalculate priorities and load average
- **On thread creation**: Initialize nice and recent_cpu, calculate initial priority

### Implementation Details

#### Thread Structure Extensions
```c
struct thread {
    // ... existing fields ...
    int nice;           /* Nice value for MLFQS */
    int recent_cpu;     /* Recent CPU time (fixed point) */
    int64_t wakeup_time; /* Time when thread should wake up */
};
```

#### Priority Calculation Formula
The priority is calculated using the formula:
```
priority = PRI_MAX - (recent_cpu / 4) - (nice * 2)
```

This ensures that:
- Threads with high recent_cpu get lower priority
- Threads with positive nice values get lower priority
- Threads with negative nice values get higher priority

#### Recent CPU Update
Recent CPU is updated using exponentially weighted moving average:
```
recent_cpu = (2 * load_avg) / (2 * load_avg + 1) * recent_cpu + nice
```

#### Load Average Update
Load average is updated every 4 ticks:
```
load_avg = (59/60) * load_avg + (1/60) * ready_threads
```

### Testing Strategy
- Test with threads having different nice values
- Verify priority changes over time based on CPU usage
- Test load average calculation
- Ensure fair scheduling among threads with similar characteristics

## File Modifications

### Modified Files
1. **threads/thread.h**: Added MLFQS fields and function declarations
2. **threads/thread.c**: Implemented MLFQS scheduler and wakeup thread
3. **devices/timer.c**: Modified timer_sleep() to use wakeup thread
4. **threads/synch.c**: Added thread priority comparison function

### New Files
1. **threads/fixed-point.h**: Fixed point arithmetic implementation
2. **lib/debug.h**: Debug utilities
3. **lib/string.h**: String manipulation functions
4. **lib/stdint.h**: Integer type definitions
5. **lib/stddef.h**: Standard definitions
6. **lib/stdio.h**: Standard I/O functions
7. **lib/stdbool.h**: Boolean type definitions
8. **lib/round.h**: Rounding utilities
9. **lib/random.h**: Random number generation
10. **lib/inttypes.h**: Integer format specifiers
11. **threads/flags.h**: CPU flags definitions
12. **threads/switch.h**: Thread switching structures
13. **devices/pit.h**: Programmable Interval Timer interface

## Algorithm Complexity

### Time Complexity
- **Priority calculation**: O(1) per thread
- **Thread selection**: O(1) - direct array access
- **Priority recalculation**: O(n) where n is number of threads
- **Wakeup thread**: O(k) where k is number of threads to wake up

### Space Complexity
- **MLFQS queues**: O(64) = O(1) constant space
- **Per-thread data**: O(1) additional space per thread

## Edge Cases Handled

1. **Priority bounds**: Ensured priority stays within [PRI_MIN, PRI_MAX]
2. **Nice value bounds**: Validated nice values are within [-20, 20]
3. **Empty queues**: Handled gracefully in scheduler
4. **Thread creation**: Proper initialization of MLFQS fields
5. **Thread destruction**: Cleanup of MLFQS data

## Performance Considerations

1. **Fixed point arithmetic**: Used for efficient calculations without floating point
2. **Direct queue access**: O(1) thread selection from highest priority queue
3. **Batch updates**: Priority and load average updates every 4 ticks
4. **High priority wakeup thread**: Ensures timely thread wakeups

## Conclusion

The implementation successfully provides:
- Efficient wakeup thread system eliminating busy waiting
- Fair MLFQS scheduler with dynamic priority adjustment
- Proper handling of nice values and recent CPU tracking
- Fixed point arithmetic for precise calculations
- Integration with existing PintOS thread system

The solution meets all requirements specified in the assignment and provides a robust foundation for the PintOS operating system.
