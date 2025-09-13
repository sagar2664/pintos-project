#!/bin/bash

# Test script for PintOS user program assignment

echo "=== PintOS User Program Assignment Test Script ==="
echo

# Check if we're in the right directory
if [ ! -d "userprog" ]; then
    echo "Error: Please run this script from the Kernel directory"
    exit 1
fi

# Create build directory if it doesn't exist
mkdir -p userprog/build

# Build the project
echo "Building PintOS..."
cd userprog
make clean
make all
if [ $? -ne 0 ]; then
    echo "Error: Build failed"
    exit 1
fi
echo "Build successful!"
echo

# Build examples
echo "Building example programs..."
cd ../examples
make clean
make all
if [ $? -ne 0 ]; then
    echo "Error: Example build failed"
    exit 1
fi
echo "Examples built successfully!"
echo

# Go back to build directory
cd ../userprog/build

# Create file system
echo "Creating file system..."
pintos-mkdisk filesys.dsk --filesys-size=2
if [ $? -ne 0 ]; then
    echo "Error: Failed to create file system disk"
    exit 1
fi
echo "File system disk created!"
echo

# Format file system
echo "Formatting file system..."
pintos -f -q
if [ $? -ne 0 ]; then
    echo "Error: Failed to format file system"
    exit 1
fi
echo "File system formatted!"
echo

# Install example programs
echo "Installing example programs..."
for prog in hello echo cat rm touch cp wc grep head; do
    if [ -f "../../examples/$prog" ]; then
        echo "Installing $prog..."
        pintos -p "../../examples/$prog" -a "$prog" -- -q
        if [ $? -ne 0 ]; then
            echo "Warning: Failed to install $prog"
        fi
    fi
done
echo "Programs installed!"
echo

# Test basic functionality
echo "Testing basic functionality..."

# Test hello program
echo "Testing hello program..."
pintos -q run 'hello'
if [ $? -eq 0 ]; then
    echo "✓ Hello program test passed"
else
    echo "✗ Hello program test failed"
fi
echo

# Test echo program (without arguments for now)
echo "Testing echo program..."
pintos -q run 'echo'
if [ $? -eq 0 ]; then
    echo "✓ Echo program test passed"
else
    echo "✗ Echo program test failed"
fi
echo

# Test file operations
echo "Testing file operations..."

# Create a test file
echo "Creating test file..."
pintos -q run 'touch test.txt'
if [ $? -eq 0 ]; then
    echo "✓ Touch command test passed"
else
    echo "✗ Touch command test failed"
fi
echo

# List files
echo "Listing files..."
pintos -q ls
if [ $? -eq 0 ]; then
    echo "✓ List command test passed"
else
    echo "✗ List command test failed"
fi
echo

# Test cat program
echo "Testing cat program..."
pintos -q run 'cat test.txt'
if [ $? -eq 0 ]; then
    echo "✓ Cat command test passed"
else
    echo "✗ Cat command test failed"
fi
echo

# Test rm program
echo "Testing rm program..."
pintos -q run 'rm test.txt'
if [ $? -eq 0 ]; then
    echo "✓ Remove command test passed"
else
    echo "✗ Remove command test failed"
fi
echo

# Test cp program
echo "Testing cp program..."
pintos -q run 'cp hello test_copy'
if [ $? -eq 0 ]; then
    echo "✓ Copy command test passed"
else
    echo "✗ Copy command test failed"
fi
echo

# Test wc program
echo "Testing wc program..."
pintos -q run 'wc hello'
if [ $? -eq 0 ]; then
    echo "✓ Word count command test passed"
else
    echo "✗ Word count command test failed"
fi
echo

# Test grep program
echo "Testing grep program..."
pintos -q run 'grep hello hello'
if [ $? -eq 0 ]; then
    echo "✓ Grep command test passed"
else
    echo "✗ Grep command test failed"
fi
echo

# Test head program
echo "Testing head program..."
pintos -q run 'head hello'
if [ $? -eq 0 ]; then
    echo "✓ Head command test passed"
else
    echo "✗ Head command test failed"
fi
echo

echo "=== Test Summary ==="
echo "Basic PintOS functionality has been tested."
echo "Note: Some tests may fail until argument passing is fully implemented."
echo
echo "To run individual tests:"
echo "  cd userprog/build"
echo "  pintos -q run 'program_name'"
echo
echo "To test with arguments (after implementing argument passing):"
echo "  pintos -q run 'echo hello world'"
echo
echo "To clean up:"
echo "  make clean"
echo "  rm -f filesys.dsk"
