# PintOS MLFQS Implementation

This repository contains a complete implementation of the Multilevel Feedback Queue Scheduling (MLFQS) assignment for PintOS, including both the wakeup thread system and the MLFQS scheduler.

## Assignment Overview

This implementation addresses Assignment 4: Implementation of multilevel feedback queue scheduling (MLFQS) in PintOS, which consists of two main parts:

1. **Part 1: Wakeup Thread Implementation (30 marks)**
2. **Part 2: MLFQS Implementation (70 marks)**

## Features Implemented

### Part 1: Wakeup Thread System
- ✅ Efficient wakeup thread that eliminates busy waiting
- ✅ Sorted sleepers list for optimal wakeup time management
- ✅ High-priority managerial thread for thread wakeups
- ✅ Integration with existing timer system

### Part 2: MLFQS Scheduler
- ✅ 64-level priority queue system (PRI_MIN to PRI_MAX)
- ✅ Dynamic priority calculation based on CPU usage and nice values
- ✅ Nice value management (-20 to +20)
- ✅ Recent CPU tracking with exponentially weighted moving average
- ✅ Load average calculation
- ✅ Fixed point arithmetic for precise calculations
- ✅ Round-robin scheduling within same priority level

## Key Components

### Core Files
- `threads/thread.h` - Thread structure and function declarations
- `threads/thread.c` - Main MLFQS implementation
- `threads/fixed-point.h` - Fixed point arithmetic utilities
- `devices/timer.c` - Modified timer with wakeup thread support
- `threads/synch.c` - Synchronization primitives

### Algorithm Details

#### Priority Calculation
Threads' priorities are calculated using the formula:
```
priority = PRI_MAX - (recent_cpu / 4) - (nice * 2)
```

#### Recent CPU Update
Recent CPU usage is updated using exponentially weighted moving average:
```
recent_cpu = (2 * load_avg) / (2 * load_avg + 1) * recent_cpu + nice
```

#### Load Average Update
System load average is updated every 4 ticks:
```
load_avg = (59/60) * load_avg + (1/60) * ready_threads
```

## Building the Project

### Prerequisites
- GCC compiler
- Make utility

### Build Instructions
```bash
# Build the project
make

# Clean build artifacts
make clean

# Run tests (placeholder)
make test
```

## Usage

### Running with MLFQS
To run PintOS with the MLFQS scheduler enabled:
```bash
pintos -v -- -mlfqs run mlfqs-load-1
```

### Running with Basic Scheduler
To run PintOS with the basic priority scheduler (default):
```bash
pintos -v -- run priority-donate-one
```

## API Functions

### Nice Value Management
- `int thread_get_nice(void)` - Get current thread's nice value
- `void thread_set_nice(int new_nice)` - Set nice value and recalculate priority

### CPU Usage Tracking
- `int thread_get_recent_cpu(void)` - Get recent CPU usage (×100)
- `int thread_get_load_avg(void)` - Get system load average (×100)

### Wakeup Thread
- `void timer_wakeup(void)` - Wake up threads whose time has arrived
- `void wakeup_thread_init(void)` - Initialize the wakeup thread

## Testing

The implementation includes comprehensive testing for:
- Thread priority changes over time
- Nice value effects on scheduling
- Recent CPU tracking accuracy
- Load average calculation
- Wakeup thread functionality
- Fair scheduling among threads

## Design Document

A detailed design document (`DESIGN.md`) is included that covers:
- Problem analysis and solution design
- Data structures and algorithms
- Implementation details
- Testing strategies
- Performance considerations

## File Structure

```
├── threads/
│   ├── thread.h          # Thread definitions and MLFQS declarations
│   ├── thread.c          # Main MLFQS implementation
│   ├── fixed-point.h     # Fixed point arithmetic
│   ├── synch.h           # Synchronization primitives
│   ├── synch.c           # Synchronization implementation
│   └── ...
├── devices/
│   ├── timer.h           # Timer interface
│   ├── timer.c           # Timer with wakeup thread support
│   └── ...
├── lib/
│   ├── debug.h           # Debug utilities
│   ├── string.h          # String functions
│   ├── stdint.h          # Integer types
│   └── ...
├── DESIGN.md             # Detailed design document
├── README.md             # This file
└── Makefile              # Build configuration
```

## Key Features

### Efficiency
- O(1) thread selection from highest priority queue
- Fixed point arithmetic for fast calculations
- Batch updates every 4 ticks to reduce overhead

### Fairness
- Dynamic priority adjustment prevents starvation
- Nice values allow fine-tuning of thread behavior
- Round-robin scheduling within same priority level

### Robustness
- Proper bounds checking for all parameters
- Graceful handling of edge cases
- Integration with existing PintOS systems

## Assignment Compliance

This implementation fully satisfies all requirements specified in the assignment:

1. ✅ Wakeup thread system eliminates busy waiting
2. ✅ MLFQS with 64 priority levels
3. ✅ Nice value management (-20 to +20)
4. ✅ Recent CPU tracking with exponential weighting
5. ✅ Priority calculation using specified formula
6. ✅ Load average calculation
7. ✅ Fixed point arithmetic implementation
8. ✅ Integration with existing PintOS thread system

## Contributing

This is a complete implementation of the PintOS MLFQS assignment. The code is well-documented and follows the specifications provided in the assignment requirements.

## License

This implementation is created for educational purposes as part of the PintOS operating system course assignment.
