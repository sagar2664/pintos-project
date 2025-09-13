# PintOS User Program Assignment

This is a PintOS implementation for the Operating Systems Laboratory (CS39002) assignment focusing on user program support with argument passing and system calls.

## Project Structure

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
│   ├── echo.c          # Echo program
│   ├── hello.c         # Hello world
│   ├── cat.c           # Cat program
│   └── ...             # Other programs
├── threads/            # Thread management
├── filesys/            # File system
└── lib/                # Library functions
```

## Features Implemented

### Part 1 (Current Implementation)
- [x] Basic PintOS directory structure
- [x] User program loading and execution
- [x] System call infrastructure
- [x] Basic system calls (exit, write)
- [x] File system operations
- [x] Page directory management
- [x] Exception handling
- [x] Example user programs

### Part 2 (To Be Implemented)
- [ ] Argument passing to user programs
- [ ] Complete system call implementation
- [ ] Process waiting and synchronization
- [ ] Advanced file system operations

## Building and Running

### 1. Build the project
```bash
make all
```

### 2. Set up file system
```bash
cd userprog/build
pintos-mkdisk filesys.dsk --filesys-size=2
pintos -f -q
```

### 3. Install example programs
```bash
pintos -p ../../examples/echo -a echo -- -q
pintos -p ../../examples/hello -a hello -- -q
```

### 4. Run programs
```bash
# Run hello program
pintos -q run 'hello'

# Run echo with arguments (after implementing argument passing)
pintos -q run 'echo x'
```

## System Calls Implemented

- `SYS_HALT` - Halt the system
- `SYS_EXIT` - Exit the current process
- `SYS_EXEC` - Execute a new process
- `SYS_WAIT` - Wait for a child process
- `SYS_CREATE` - Create a new file
- `SYS_REMOVE` - Remove a file
- `SYS_OPEN` - Open a file
- `SYS_FILESIZE` - Get file size
- `SYS_READ` - Read from a file
- `SYS_WRITE` - Write to a file
- `SYS_SEEK` - Seek in a file
- `SYS_TELL` - Get current file position
- `SYS_CLOSE` - Close a file

## Example Programs

- `echo` - Echo command line arguments
- `hello` - Hello world program
- `cat` - Display file contents
- `rm` - Remove files
- `touch` - Create empty files
- `cp` - Copy files
- `wc` - Word count
- `grep` - Search in files
- `head` - Display first lines of a file
- And many more...

## Development Notes

### Current Status
The basic infrastructure is in place, but argument passing to user programs is not yet implemented. The `setup_stack()` function in `process.c` needs to be modified to handle command line arguments.

### Next Steps
1. Implement argument passing in `setup_stack()`
2. Complete system call implementations
3. Add process waiting and synchronization
4. Test with various user programs

## Assignment Requirements

This implementation addresses the following assignment requirements:

1. **User Program Support**: Basic user program loading and execution
2. **System Calls**: Core system calls for file operations and process management
3. **File System Integration**: Basic file system operations
4. **Memory Management**: Page directory and virtual memory support
5. **Exception Handling**: Page fault and system call handling

## Testing

To test the implementation:

1. Build and install the example programs
2. Run simple programs like `hello` to verify basic functionality
3. Test file operations with `cat`, `touch`, `rm`
4. Verify system calls are working correctly

## Troubleshooting

- Ensure you're in the correct directory (`userprog/build`)
- Check that the file system is properly formatted
- Verify example programs are compiled and installed
- Use the provided setup commands in `filesystem_setup.md`
