# PintOS File System Setup

This document provides the commands needed to set up a basic file system for the PintOS user program assignment.

## Commands to Run

### 1. Create a simulated disk with file system partition
```bash
cd userprog/build
pintos-mkdisk filesys.dsk --filesys-size=2
```

### 2. Format the file system partition
```bash
pintos -f -q
```

### 3. Copy example programs to the file system
```bash
# Copy echo program
pintos -p ../../examples/echo -a echo -- -q

# Copy hello program
pintos -p ../../examples/hello -a hello -- -q

# Copy cat program
pintos -p ../../examples/cat -a cat -- -q

# Copy other programs as needed
pintos -p ../../examples/rm -a rm -- -q
pintos -p ../../examples/touch -a touch -- -q
pintos -p ../../examples/cp -a cp -- -q
pintos -p ../../examples/wc -a wc -- -q
pintos -p ../../examples/grep -a grep -- -q
pintos -p ../../examples/head -a head -- -q
```

### 4. Run a program with arguments
```bash
# Run echo with argument
pintos -q run 'echo x'

# Run hello program
pintos -q run 'hello'

# Run cat program
pintos -q run 'cat hello'
```

### 5. Combined command for quick setup
```bash
pintos-mkdisk filesys.dsk --filesys-size=2
pintos -p ../../examples/echo -a echo -- -f -q run 'echo x'
```

### 6. File system management commands
```bash
# List files in the file system
pintos -q ls

# Remove a file
pintos -q rm file

# Print file contents
pintos -q cat file
```

## Notes

- The `-f` option causes the file system to be formatted
- The `-q` option causes PintOS to exit as soon as the format is done
- The `-p` option copies a file into the Pintos file system
- The `-a` option specifies the name of the file in the file system
- The `--` is needed because `-p` is for the pintos script, not for the simulated kernel
- The `-g` option copies files out of the VM (similar to `-p` but in reverse)

## Troubleshooting

If you encounter issues:
1. Make sure you're in the `userprog/build` directory
2. Check that the example programs are compiled
3. Ensure the file system disk is created before trying to copy files
4. Use the combined command for quick testing
