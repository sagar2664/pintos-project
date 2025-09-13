# Makefile for PintOS MLFQS Implementation

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
INCLUDES = -I. -Ilib -Ithreads -Idevices

# Source directories
LIB_DIR = lib
THREADS_DIR = threads
DEVICES_DIR = devices

# Source files
LIB_SOURCES = $(wildcard $(LIB_DIR)/*.c)
THREADS_SOURCES = $(wildcard $(THREADS_DIR)/*.c)
DEVICES_SOURCES = $(wildcard $(DEVICES_DIR)/*.c)

# Object files
LIB_OBJECTS = $(LIB_SOURCES:.c=.o)
THREADS_OBJECTS = $(THREADS_SOURCES:.c=.o)
DEVICES_OBJECTS = $(DEVICES_SOURCES:.c=.o)

# Target executable
TARGET = pintos

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(LIB_OBJECTS) $(THREADS_OBJECTS) $(DEVICES_OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(LIB_OBJECTS) $(THREADS_OBJECTS) $(DEVICES_OBJECTS) $(TARGET)

# Install dependencies (if needed)
install-deps:
	@echo "Installing dependencies..."
	@echo "This is a basic implementation - no external dependencies required"

# Run tests (placeholder)
test:
	@echo "Running tests..."
	@echo "Test implementation would go here"

# Help target
help:
	@echo "Available targets:"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove build artifacts"
	@echo "  install-deps - Install dependencies"
	@echo "  test         - Run tests"
	@echo "  help         - Show this help message"

.PHONY: all clean install-deps test help
