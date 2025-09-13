# Main Makefile for PintOS

# Default target
all: userprog examples

# Build userprog
userprog:
	$(MAKE) -C userprog

# Build examples
examples:
	$(MAKE) -C examples

# Clean everything
clean:
	$(MAKE) -C userprog clean
	$(MAKE) -C examples clean

# Install examples to file system
install: examples
	@echo "Installing examples to file system..."
	@echo "Run the following commands in userprog/build:"
	@echo "pintos-mkdisk filesys.dsk --filesys-size=2"
	@echo "pintos -f -q"
	@for prog in echo hello cat rm touch cp wc grep head; do \
		echo "pintos -p ../../examples/$$prog -a $$prog -- -q"; \
	done

.PHONY: all userprog examples clean install
