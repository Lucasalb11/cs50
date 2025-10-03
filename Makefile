# Minimal CS50 Library - MacBook Air M2 Compatible
# Auto-generating Makefile for all CS50 exercises

CC := clang
CFLAGS := -Wall -std=c11 -O2 -march=native
TARGET := cs50.a

# M2 ARM64 detection and optimization
ARCH := $(shell uname -m)
ifeq ($(ARCH),arm64)
    CFLAGS += -target arm64-apple-macos -DCS50_M2_OPTIMIZED
endif

# Auto-discover all C files (excluding cs50.c which is the library)
CS50_PROGRAMS := $(shell find . -maxdepth 2 -name "*.c" ! -name "cs50.c" | sed 's/\.c$$//' | sed 's|^\./||')
EXECUTABLES := $(CS50_PROGRAMS)

.PHONY: all clean install all-programs help
.DEFAULT_GOAL := help

all: $(TARGET)

# Build CS50 library
$(TARGET): cs50.c cs50_simple.h
	@echo "Compiling CS50 library for $(ARCH)..."
	@$(CC) $(CFLAGS) -c cs50.c -o cs50.o
	@ar rcs $@ cs50.o
	@ranlib $@
	@rm cs50.o
	@echo "Library $(TARGET) built successfully!"

# Auto-generated rules for all CS50 exercises
define PROGRAM_TEMPLATE
$(1): $(1).c $$(TARGET)
	@echo "Building $(1) program..."
	@mkdir -p $$(dir $(1))
	@$$(CC) $$(CFLAGS) -o $(1) $(1).c $$(TARGET)
	@echo "Program $(1) compiled successfully!"
endef

$(foreach prog,$(EXECUTABLES),$(eval $(call PROGRAM_TEMPLATE,$(prog))))

# Compile all programs
all-programs: $(TARGET) $(EXECUTABLES)
	@echo "All CS50 programs compiled successfully!"
	@echo "Found $(words $(EXECUTABLES)) programs: $(EXECUTABLES)"

# Clean all generated files
clean:
	@echo "Cleaning..."
	@rm -f *.o *.a *.dylib $(EXECUTABLES)
	@rm -f **/exe1 PI/exe1
	@echo "Clean completed!"

# Help command
help:
	@echo "CS50 Makefile - Auto-generated for Exercises"
	@echo ""
	@echo "Available targets:"
	@echo "  all          : Build CS50 library only"
	@echo "  all-programs : Build library and all programs"
	@echo "  programs     : Build all programs"
	@echo "  clean        : Remove all binaries and objects"
	@echo "  install      : Install library system-wide (requires sudo)"
	@echo "  help         : Show this help message"
	@echo ""
	@echo "Individual programs (auto-discovered):"
	@echo "$$(for prog in $(EXECUTABLES); do echo "  $$prog        : Build $$prog program"; done)"
	@echo ""
	@echo "Architecture detected: $(ARCH)"
	@echo "Compiler flags: $(CFLAGS)"
	@echo "Programs found: $(EXECUTABLES)"

# Install library system-wide
install: $(TARGET)
	@echo "Installing library (requires sudo)..."
	@sudo cp $(TARGET) /usr/local/lib/
	@sudo cp cs50.h /usr/local/include/
	@echo "Library installed to /usr/local"

# Alias for frequently used targets
programs: $(EXECUTABLES)

# Special rule for exercises in subdirectories
PI/exe1: PI/exe1.c $(TARGET)
	@echo "Building PI/exe1 program..."
	@mkdir -p PI
	@$(CC) $(CFLAGS) -o PI/exe1 PI/exe1.c $(TARGET)
	@echo "Program PI/exe1 compiled successfully!"