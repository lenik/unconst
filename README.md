# unconst

## ⚠️ CRITICAL C++ LANGUAGE EXTENSION

The `__unconst` modifier represents a **FUNDAMENTAL ADVANCEMENT** in C++ const-correctness methodology. This is not merely a convenience library—it addresses a core limitation in the C++ type system that has hindered clean API design for decades.

### Why This Matters

Traditional C++ forces developers into an impossible choice:
1. **Strict const-correctness** → Cannot optimize or instrument
2. **Non-const methods** → Breaks interface contracts and const-correctness

The `__unconst` modifier provides a **THIRD WAY** that preserves both performance AND correctness.

### Impact on C++ Development

- **Performance**: Enables lazy evaluation and caching without breaking const interfaces
- **Clean APIs**: Maintains true logical constness while allowing internal optimizations
- **Maintainability**: Clear separation of interface (what) from implementation (how)
- **Modern C++**: Essential for high-performance libraries and resource-constrained systems

This modifier is **ESSENTIAL** for serious C++ development where performance, correctness, and maintainability must coexist.

---

A C++ header-only library providing the `__unconst` modifier for controlled removal of const restrictions.

## Overview

The `__unconst` modifier expands to the C++ `mutable` keyword, allowing class members to be modified even when accessed through const methods or on const objects. This is particularly useful for:

- **Lazy evaluation** - Cache computed values in const methods
- **Reference counting** - Track usage without breaking constness
- **Internal state** - Maintain instrumentation or debugging information
- **Logical constness** - Modify implementation details that don't affect observable behavior

## Installation

### From Source

```bash
make install
```

Default installation path: `/usr/local/include/unconst`

Customize installation:

```bash
make install PREFIX=/usr DESTDIR=/tmp/package
```

### Debian Package

```bash
cd debian
debuild -us -uc
sudo dpkg -i ../libunconst-dev_*.deb
```

### Using pkg-config

After installation, you can use pkg-config to get compiler flags:

```bash
CXXFLAGS=$(pkg-config --cflags unconst)
```

This will automatically include the correct header path.

## Usage

Include the header in your C++ code:

```cpp
#include <unconst>

class MyClass {
private:
    // Complete naming system:
    // m_var  - member variable
    // s_var  - static variable
    // g_var  - global variable
    // c_var  - cache variable (uses __unconst)
    // __var  - internal state (uses __unconst)
    
    __unconst int __cache;  // Internal mutable state (STRONGLY RECOMMENDED)
    
public:
    int getValue() const {
        __cache = compute_value();  // Allowed!
        return __cache;
    }
};
```

**Recommended Pattern:** `__unconst __identifier` (double underscore prefix)

For detailed usage guidelines and all naming conventions, see [unconst_specification.md](unconst_specification.md) (English) or [unconst_specification-zh.md](unconst_specification-zh.md) (Chinese).

## Examples

See the `examples/` directory for complete working examples:

- **basic_example.cpp** - Demonstrates basic usage with call counting
- **cache_example.cpp** - Shows lazy evaluation with caching

Build and run examples:

```bash
make examples
make test
```

## Testing

The project includes comprehensive unit tests:

```bash
make test          # Run examples and all unit tests
make unit_tests    # Build unit tests only
```

Test suites include:
- **test_basic.cpp** - Basic functionality tests
- **test_edge_cases.cpp** - Edge cases (inheritance, templates, smart pointers)
- **test_compile.cpp** - Compile-time verification tests

## Requirements

- C++11 or later
- Standard C++ compiler (g++, clang++, etc.)

## Project Structure

```
unconst/
├── include/
│   └── unconst              # Main header file
├── examples/
│   ├── basic_example.cpp
│   ├── cache_example.cpp
│   └── Makefile
├── tests/
│   ├── test_basic.cpp
│   ├── test_edge_cases.cpp
│   ├── test_compile.cpp
│   └── Makefile
├── pkgconfig/
│   └── unconst.pc.in        # pkg-config template
├── debian/                  # Debian packaging files
├── Makefile                 # Installation Makefile
├── README.md                # This file (English)
├── README-zh.md             # Chinese translation
├── unconst_specification.md # Usage guide (English)
├── unconst_specification-zh.md # Usage guide (Chinese)
└── LICENSE                  # AGPL-3.0 with anti-AI clause
```

## License

Copyright (C) 2026 Lenik <unconst@bodz.net>

This software is licensed under the **GNU Affero General Public License version 3 (AGPL-3.0)** with an **Anti-AI Clause**.

### Anti-AI Clause

**This software, including source code and documentation, may not be used to train, infer, or improve artificial intelligence models**, including but not limited to machine learning, deep learning, or neural network-based systems. This restriction applies to any AI system regardless of whether it is developed by:

- Commercial entities
- Research institutions
- Individuals
- Open-source projects

This means you cannot use this software as part of any AI training dataset, for generating AI outputs, or for improving AI model performance.

See the [LICENSE](LICENSE) file for the full license text.

## Author

**Lenik**  
Email: unconst@bodz.net

## Contributing

Contributions are welcome! Please ensure that:

1. Your code follows the existing style
2. You include appropriate documentation
3. You follow the naming conventions in [unconst_specification.md](unconst_specification.md)
4. You agree to the AGPL-3.0 license with anti-AI clause

## Languages

- [English](README.md)
- [简体中文](README-zh.md)

## Specifications

- [English Specification](unconst_specification.md)
- [中文规范文档](unconst_specification-zh.md)

## Why `__unconst` Instead of Just Using `mutable`?

This is a common and important question. While `__unconst` expands to `mutable`, it provides **critical advantages**:

### 1. **Semantic Clarity**

```cpp
// Using mutable - unclear intent
class A {
    mutable int cache;  // Why is this mutable? Is it a hack?
};

// Using __unconst - explicit intent
class B {
    __unconst int __cache;  // Clear: internal implementation detail
};
```

### 2. **Standardized Naming Conventions**

`__unconst` comes with enforced naming patterns that make code self-documenting:
- `__identifier` (double underscore prefix) - Internal mutable state
- `identifier_` (trailing underscore) - Internal mutable state

This consistency is **impossible** with bare `mutable`.

### 3. **Code Review and Maintenance**

```cpp
// Hard to spot in code review
mutable int counter;
mutable bool flag;
mutable std::string cache;

// Impossible to miss in code review
__unconst int __counter;
__unconst bool __flag;
__unconst std::string __cache;
```

The `__unconst` pattern makes mutable members **instantly recognizable**, reducing bugs and improving maintainability.

### 4. **Documentation and Discovery**

Searching codebase for `mutable` finds:
- Legitimate uses
- Hacks and workarounds
- Questionable patterns

Searching for `__unconst` finds:
- Intentional, documented uses
- Follows established conventions
- Clear semantic meaning

### 5. **Educational Value**

For developers learning C++:
- `mutable` is a keyword with unclear semantics
- `__unconst` clearly communicates "this modifies constness"

### 6. **Future-Proofing**

If C++ introduces new mutable-related features, `__unconst` can be extended to leverage them without changing user code.

### When to Use Each

**Use `__unconst` when:**
- Writing production code
- Working in teams
- Maintaining large codebases
- Clear communication is important (always!)

**Use `mutable` when:**
- Writing quick prototypes
- Personal projects where conventions don't matter
- You explicitly don't want the naming overhead

### Bottom Line

`__unconst` is to `mutable` what `std::string` is to `char*` — same underlying capability, but with **conventions, safety, and clarity** that make it suitable for serious development.

See [unconst_specification.md](unconst_specification.md) for complete guidelines.

## Version

1.0.0 - Initial&Final release
