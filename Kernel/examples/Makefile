# Makefile for PintOS example programs

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
LDFLAGS = -static -nostdlib -Wl,--entry=_start -Wl,--build-id=none

# Source files
SOURCES = $(wildcard *.c)
TARGETS = $(SOURCES:.c=)

# Default target
all: $(TARGETS)

# Build each program
%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Clean up
clean:
	rm -f $(TARGETS)

# Install programs to file system
install: all
	@echo "Installing programs to file system..."
	@echo "Run the following commands in userprog/build:"
	@echo "pintos-mkdisk filesys.dsk --filesys-size=2"
	@echo "pintos -f -q"
	@for prog in $(TARGETS); do \
		echo "pintos -p ../../examples/$$prog -a $$prog -- -q"; \
	done

.PHONY: all clean install
