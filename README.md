# CS50 C Programming Exercises

A collection of C programming exercises and examples from CS50 course, optimized for MacBook Air M2 (ARM64 architecture).

## 📋 Included Programs

- **Hello World** (`hello.c`) - Basic printf example
- **Addition Calculator** (`addition.c`) - Input/output with get_long()
- **Division Calculator** (`truncation.c`) - Float division demonstration
- **Conditional Logic** (`conditions.c`) - If/else statements
- **Exercise 1** (`ex1.c`) - Additional practice problems
- **PI Exercises** (`PI/exe1.c`) - Program in subdirectory

## 🚀 Quick Start

### Prerequisites
- macOS with ARM64 architecture (M1/M2 Macs)
- Clang compiler (included with Xcode Command Line Tools)

### Compilation

```bash
# Clone repository
git clone <repository-url>
cd C

# Build CS50 library
make all

# Build all programs
make all-programs

# Run a specific program
make hello && ./hello
make addition && ./addition
make conditions && ./conditions
```

## 🛠️ Features

- **Auto-generated Makefile** - Automatically detects and builds all `.c` files
- **Optimized for M2** - Platform-specific optimizations for ARM64
- **CS50 Library** - Minimal implementation of CS50 functions
- **Cross-platform** - Compatible with macOS, Linux, and other Unix systems

## 📚 Available Make Targets

```bash
make help              # Show all targets
make all               # Build CS50 library only
make all-programs      # Build library and all programs
make programs          # Build only programs
make clean             # Remove all binaries
make install           # Install library system-wide (requires sudo)
```

## 🏗️ Project Structure

```
C/
├── cs50.c           # CS50 library implementation
├── cs50.h           # CS50 library headers
├── cs50_simple.h    # Simplified CS50 headers
├── Makefile         # Auto-generating build system
├── hello.c          # Hello world program
├── addition.c       # Addition calculator
├── truncation.c     # Division demonstration
├── conditions.c     # Conditional statements
├── ex1.c           # Exercise problems
└── PI/
    └── exe1.c      # Subdirectory example
```

## 🔧 CS50 Functions Available

- `get_string()` - Input string from user
- `get_char()` - Input single character
- `get_int()` - Input integer
- `get_long()` - Input long integer
- `get_float()` - Input float number
- `get_double()` - Input double number

## 💡 Usage Examples

```c
#include <stdio.h>
#include "cs50_simple.h"

int main(void) {
    int x = get_int("Enter x: ");
    int y = get_int("Enter y: ");
    printf("Sum: %i\n", x + y);
    return 0;
}
```

## 🤝 Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/new-exercise`)
3. Commit your changes (`git commit -m 'Add new exercise'`)
4. Push to the branch (`git pushorigin feature/new-exercise`)
5. Open a Pull Request

## 📄 License

This project follows the CS50 license terms. See the original CS50 repository for license details.

## 🙏 Acknowledgments

- CS50 Harvard Course
- Original CS50 library developers
- ARM64 optimization community
