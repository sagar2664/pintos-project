# PintOS User Program Assignment Implementation Guide

This guide provides a comprehensive overview of the PintOS implementation for the Operating Systems Laboratory assignment.

## Project Overview

This implementation provides:
- User program loading and execution
- Basic system call infrastructure
- File system operations
- Process management
- Thread synchronization
- Memory management

## Key Features Implemented

### 1. User Program Support
- **Process Creation**: `process_create_initd()` creates the initial user process
- **Process Loading**: `load()` loads ELF executables into memory
- **Stack Setup**: `setup_stack()` sets up the user stack
- **Process Cleanup**: `process_cleanup()` frees process resources

### 2. System Calls
- **SYS_HALT**: Shutdown the system
- **SYS_EXIT**: Exit the current process
- **SYS_EXEC**: Execute a new process
- **SYS_WAIT**: Wait for a child process
- **SYS_CREATE**: Create a new file
- **SYS_REMOVE**: Remove a file
- **SYS_OPEN**: Open a file
- **SYS_FILESIZE**: Get file size
- **SYS_READ**: Read from a file
- **SYS_WRITE**: Write to a file
- **SYS_SEEK**: Seek in a file
- **SYS_TELL**: Get current file position
- **SYS_CLOSE**: Close a file

### 3. File System
- **File Operations**: Create, read, write, delete files
- **Directory Support**: Basic directory operations
- **Free Map**: Track free disk sectors
- **Inode Management**: File metadata and data blocks
- **Cache**: Block-level caching for performance

### 4. Memory Management
- **Page Directory**: 64-bit page table management
- **Virtual Memory**: User and kernel address spaces
- **Page Allocation**: User and kernel page pools
- **Memory Protection**: User memory access validation

### 5. Thread Management
- **Thread Creation**: Create new threads
- **Thread Scheduling**: Round-robin scheduling
- **Thread Synchronization**: Semaphores, locks, condition variables
- **Thread Cleanup**: Proper resource cleanup

## File Structure

```
Kernel/
├── userprog/           # User program support
│   ├── src/            # Source files
│   │   ├── process.c   # Process management
│   │   ├── syscall.c   # System call implementation
│   │   ├── pagedir.c   # Page directory management
│   │   └── exception.c # Exception handling
│   └── build/          # Build directory
├── examples/           # Example user programs
│   ├── hello.c         # Hello world
│   ├── echo.c          # Echo program
│   ├── cat.c           # Cat program
│   └── ...             # Other programs
├── threads/            # Thread management
│   ├── thread.c        # Thread implementation
│   ├── synch.c         # Synchronization primitives
│   └── ...             # Other thread files
├── filesys/            # File system
│   ├── filesys.c       # File system implementation
│   ├── file.c          # File operations
│   └── ...             # Other file system files
└── lib/                # Library functions
    ├── string.h        # String functions
    ├── stdlib.h        # Standard library
    └── ...             # Other library files
```

## Building and Running

### 1. Build the Project
```bash
make all
```

### 2. Set Up File System
```bash
cd userprog/build
pintos-mkdisk filesys.dsk --filesys-size=2
pintos -f -q
```

### 3. Install Example Programs
```bash
pintos -p ../../examples/hello -a hello -- -q
pintos -p ../../examples/echo -a echo -- -q
# ... install other programs
```

### 4. Run Programs
```bash
# Run hello program
pintos -q run 'hello'

# Run echo program
pintos -q run 'echo'

# Run with arguments (after implementing argument passing)
pintos -q run 'echo hello world'
```

## Testing

Use the provided test script:
```bash
chmod +x test_pintos.sh
./test_pintos.sh
```

## Current Status

### Completed
- [x] Basic PintOS directory structure
- [x] User program loading and execution
- [x] System call infrastructure
- [x] File system operations
- [x] Thread management
- [x] Memory management
- [x] Example user programs
- [x] Build system

### In Progress
- [ ] Argument passing to user programs
- [ ] Complete process waiting implementation
- [ ] Advanced file system features

### To Do
- [ ] Implement proper argument passing in `setup_stack()`
- [ ] Complete `process_wait()` function
- [ ] Add more system calls
- [ ] Improve error handling
- [ ] Add more test cases

## Implementation Notes

### Argument Passing
The current implementation sets up a basic stack without arguments. To implement full argument passing:

1. Parse the command line arguments
2. Set up argc and argv on the user stack
3. Push arguments in the correct order
4. Align the stack pointer

### Process Waiting
The current `process_wait()` function uses an infinite loop to prevent PintOS from exiting. A proper implementation would:

1. Track child processes
2. Wait for specific child to exit
3. Return exit status
4. Handle process cleanup

### System Calls
The system call infrastructure is in place, but some calls need more complete implementations:

1. `SYS_EXEC`: Currently returns -1 (not implemented)
2. `SYS_WAIT`: Currently returns -1 (not implemented)
3. Other calls have basic implementations

## Troubleshooting

### Common Issues
1. **Build Errors**: Check that all dependencies are installed
2. **File System Errors**: Ensure the file system is properly formatted
3. **Program Crashes**: Check for memory access violations
4. **System Call Failures**: Verify system call numbers and parameters

### Debug Tips
1. Use `printf()` statements for debugging
2. Check the PintOS documentation for system call details
3. Verify memory addresses and stack layout
4. Test with simple programs first

## Assignment Requirements

This implementation addresses the following assignment requirements:

1. **User Program Support**: Basic user program loading and execution
2. **System Calls**: Core system calls for file operations and process management
3. **File System Integration**: Basic file system operations
4. **Memory Management**: Page directory and virtual memory support
5. **Exception Handling**: Page fault and system call handling

## Next Steps

1. Implement argument passing in `setup_stack()`
2. Complete the `process_wait()` function
3. Add more system calls as needed
4. Test with various user programs
5. Optimize performance and memory usage

## Resources

- [PintOS Documentation](https://web.stanford.edu/class/cs140/projects/pintos/pintos_3.html)
- [System Call Reference](https://web.stanford.edu/class/cs140/projects/pintos/pintos_3.html#SEC131)
- [Memory Layout](https://web.stanford.edu/class/cs140/projects/pintos/pintos_3.html#SEC132)
- [File System](https://web.stanford.edu/class/cs140/projects/pintos/pintos_3.html#SEC133)
