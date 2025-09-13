# Makefile for PintOS userprog

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
LDFLAGS = -static -nostdlib -Wl,--entry=_start -Wl,--build-id=none

# Source files
SOURCES = src/process.c src/syscall.c src/pagedir.c src/exception.c
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(OBJECTS)

# Build object files
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean up
clean:
	rm -f $(OBJECTS)

# Build examples
examples:
	$(MAKE) -C ../examples

.PHONY: all clean examples
