# __unconst Modifier Specification

## ⚠️ CRITICAL LANGUAGE EXTENSION

The `__unconst` modifier represents a **FUNDAMENTAL ENHANCEMENT** to C++ const-correctness. This specification documents usage patterns that are **ESSENTIAL** for modern C++ development.

## Why This Matters

The C++ const system has a critical flaw: it conflates **observable state** with **implementation details**. The `__unconst` modifier corrects this by:

1. **Preserving Interface Contracts** - Const methods remain logically const
2. **Enabling Optimization** - Internal caching and lazy evaluation become possible
3. **Improving Code Quality** - Clear separation of concerns between interface and implementation

This is not optional—it's **ESSENTIAL** for:
- High-performance libraries
- Clean API design
- Maintainable codebases
- Resource-constrained systems

## Overview

The `__unconst` modifier is a C++ header-only library that provides controlled removal of const restrictions by expanding to the `mutable` keyword. This specification defines the proper usage, naming conventions, and best practices for using `__unconst`.

## Installation

```bash
make install
```

After installation, include the header in your C++ code:

```cpp
#include <unconst>
```

Or when developing within the project:

```cpp
#include "unconst"
```

## Basic Usage

The `__unconst` modifier allows class members to be modified even when:
- Accessed through a const method
- The containing object is const-qualified

### Example

```cpp
#include <unconst>

class Counter {
private:
    int value;
    __unconst int call_count;  // Can be modified in const methods

public:
    Counter() : value(0), call_count(0) {}
    
    int getValue() const {
        call_count++;  // Allowed due to __unconst
        return value;
    }
};
```

## Naming Conventions

### Complete Naming System

This project uses a comprehensive naming convention system to make code self-documenting:

| Prefix | Meaning | Usage | Example |
|--------|---------|-------|---------|
| `m_` | Member variable | Regular instance members | `m_value`, `m_name` |
| `s_` | Static variable | Static class members | `s_count`, `s_instance` |
| `g_` | Global variable | Global/namespace scope | `g_config`, `g_logger` |
| `c_` | Cache variable | **`__unconst` cache fields** | `c_result`, `c_cache` |
| `__` | Internal state | **`__unconst` internal/private** | `__data`, `__flag` |
| `_` | Internal state (alt) | Alternative for internal | `data_`, `flag_` |

### Where `__unconst` Fits

The `__unconst` modifier is used with **`c_` (cache)** and **`__` (internal)** naming conventions:

1. **Cache variables** (`c_`) - For cached/memoized values
2. **Internal state** (`__`) - For counters, flags, and other internal tracking

### Recommended Patterns for `__unconst`

**ALL** `__unconst` fields MUST follow these patterns:

#### Pattern 1: Double Underscore Prefix (STRONGLY RECOMMENDED)

Prefix with `__` to indicate internal mutable state:

```cpp
class DataProcessor {
private:
    std::string data;
    __unconst std::string __cached_result;      // ✓ STRONGLY RECOMMENDED
    __unconst bool __cache_valid;               // ✓ STRONGLY RECOMMENDED
    __unconst int __access_counter;             // ✓ STRONGLY RECOMMENDED
    
public:
    std::string process() const {
        if (!__cache_valid) {
            __cached_result = compute_result();
            __cache_valid = true;
        }
        return __cached_result;
    }
};
```

**Pattern:** `__unconst __identifier`

#### Pattern 2: Trailing Underscore (ACCEPTABLE)

Add trailing underscore for internal mutable state:

```cpp
class DataProcessor {
private:
    std::string data;
    __unconst std::string cached_result_;       // ✓ ACCEPTABLE
    __unconst bool cache_valid_;                // ✓ ACCEPTABLE
    __unconst int access_counter_;              // ✓ ACCEPTABLE
    
public:
    std::string process() const {
        if (!cache_valid_) {
            cached_result_ = compute_result();
            cache_valid_ = true;
        }
        return cached_result_;
    }
};
```

**Pattern:** `__unconst identifier_`

#### Pattern 3: Combined (RARELY USED, NOT RECOMMENDED)

For special cases only, combine both conventions:

```cpp
class DataProcessor {
private:
    __unconst std::string __cached_result_;     // ⚠️ RARELY USED, NOT RECOMMENDED
    __unconst bool __cache_valid_;              // ⚠️ RARELY USED, NOT RECOMMENDED
    
public:
    // ...
};
```

**Pattern:** `__unconst __identifier_`

**Note:** This pattern is verbose and generally discouraged. Use only when extra emphasis on internal state is absolutely necessary.

## Naming Convention Examples

### ✓ Correct Usage

```cpp
#include <unconst>

// Complete naming convention system:
// m_var  - member variable
// s_var  - static variable  
// g_var  - global variable
// c_var  - cache variable (uses __unconst)
// __var  - internal state (uses __unconst)

// Example 1: Cache with __ prefix (STRONGLY RECOMMENDED)
class LazyEvaluator {
private:
    __unconst std::string __cached_value;    // ✓ STRONGLY RECOMMENDED
    __unconst bool __is_cached;              // ✓ STRONGLY RECOMMENDED
    
public:
    std::string evaluate() const {
        if (!__is_cached) {
            __cached_value = expensive_computation();
            __is_cached = true;
        }
        return __cached_value;
    }
};

// Example 2: Counter with trailing underscore (ACCEPTABLE)
class AccessTracker {
private:
    __unconst int access_count_;             // ✓ ACCEPTABLE
    __unconst int last_access_time_;         // ✓ ACCEPTABLE
    
public:
    void track() const {
        access_count_++;
        last_access_time_ = get_current_time();
    }
};

// Example 3: Reference counting with __ prefix (STRONGLY RECOMMENDED)
class RefCounted {
private:
    __unconst int __ref_count;               // ✓ STRONGLY RECOMMENDED
    
public:
    void add_ref() const { __ref_count++; }
    void release() const { __ref_count--; }
    int ref_count() const { return __ref_count; }
};

// Example 4: Cache container (STRONGLY RECOMMENDED)
class CacheContainer {
private:
    __unconst std::map<std::string, int> __cache_map;      // ✓ STRONGLY RECOMMENDED
    __unconst bool __initialization_done;                  // ✓ STRONGLY RECOMMENDED
    
public:
    void initialize() const {
        if (!__initialization_done) {
            __cache_map["default"] = 0;
            __initialization_done = true;
        }
    }
};

// Example 5: Mixed naming in real scenario
class DataProcessor {
private:
    std::string m_data;                      // Regular member
    static int s_count;                      // Static member
    __unconst std::string __cached_result;   // Internal cache (__unconst)
    __unconst int __access_counter;          // Internal counter (__unconst)
    
public:
    std::string process() const {
        __access_counter++;
        if (__cached_result.empty()) {
            __cached_result = compute(m_data);
        }
        return __cached_result;
    }
};
```

### ✗ Incorrect Usage

```cpp
#include <unconst>

// BAD: No naming convention - unclear that this is internal mutable state
class BadExample1 {
private:
    __unconst int cache;        // ✗ Avoid: looks like regular member
    __unconst bool valid;       // ✗ Avoid: confusing const-correctness
};

// BAD: Single underscore prefix (not recommended)
class BadExample2 {
private:
    __unconst int _cache;       // ✗ Avoid: single underscore can be confused with other conventions
};

// BAD: No visual distinction from regular members
class BadExample3 {
private:
    __unconst int data;         // ✗ Avoid: appears to be part of logical state
};
```

## Recommended Use Cases

### 1. Lazy Evaluation / Caching

```cpp
class Config {
private:
    std::string config_file;
    __unconst std::map<std::string, std::string> __parsed_config_;
    __unconst bool __config_loaded_;
    
    void parse_config() const {
        // Parse config file and populate __parsed_config_
        __config_loaded_ = true;
    }
    
public:
    std::string get(const std::string& key) const {
        if (!__config_loaded_) {
            parse_config();
        }
        return __parsed_config_.at(key);
    }
};
```

### 2. Reference Counting

```cpp
class SharedResource {
private:
    void* resource;
    __unconst int __ref_count_;
    
public:
    SharedResource() : resource(allocate()), __ref_count_(0) {}
    
    void add_reference() const {
        __ref_count_++;
    }
    
    void remove_reference() const {
        if (--__ref_count_ == 0) {
            deallocate(resource);
        }
    }
};
```

### 3. Debugging and Instrumentation

```cpp
class Database {
private:
    Connection conn;
    __unconst int __query_count_;
    __unconst std::chrono::time_point __last_query_time_;
    
public:
    Result query(const std::string& sql) const {
        __query_count_++;
        __last_query_time_ = std::chrono::steady_clock::now();
        return conn.execute(sql);
    }
    
    int get_query_count() const {
        return __query_count_;
    }
};
```

### 4. Memoization

```cpp
class Fibonacci {
private:
    __unconst std::map<int, long long> __memo_;
    
public:
    long long compute(int n) const {
        if (n <= 1) return n;
        
        auto it = __memo_.find(n);
        if (it != __memo_.end()) {
            return it->second;
        }
        
        long long result = compute(n - 1) + compute(n - 2);
        __memo_[n] = result;
        return result;
    }
};
```

## Best Practices

### DO:

1. **Always use naming conventions** - Prefix with `__` or suffix with `_` to clearly mark internal mutable state
2. **Use sparingly** - Only when logical constness is maintained
3. **Document the reason** - Add comments explaining why `__unconst` is needed
4. **Keep it private** - `__unconst` members should almost always be private
5. **Maintain logical constness** - The observable behavior should not change

### DON'T:

1. **Don't use for core state** - If a member represents essential object state, it shouldn't be `__unconst`
2. **Don't expose in public API** - Keep `__unconst` members private
3. **Don't use to bypass const-correctness** - Only use when it maintains logical constness
4. **Don't use without naming convention** - Always make it visually distinct

## Comparison with Alternatives

### vs. `mutable`

```cpp
// Using mutable (standard C++)
class A {
    mutable int cache;  // Works, but less explicit
};

// Using __unconst (more explicit intent)
class B {
    __unconst int __cache;  // Clear: internal mutable state
};
```

**Advantage:** `__unconst` with naming conventions makes intent clearer.

### vs. `const_cast`

```cpp
// Using const_cast (dangerous, not recommended)
void bad_approach() const {
    const_cast<int*>(&counter)->++;  // Undefined behavior if object is truly const
}

// Using __unconst (safe, well-defined)
void good_approach() const {
    __counter++;  // Well-defined behavior
}
```

**Advantage:** `__unconst` is safe and well-defined.

## Implementation Details

The `__unconst` modifier is defined as:

```cpp
#ifndef __unconst
#define __unconst mutable
#endif
```

This simple macro expands to the C++ `mutable` keyword, which is the standard way to allow modification of class members in const methods.

## Thread Safety Considerations

`__unconst` members are not automatically thread-safe. If multiple threads may access `__unconst` members concurrently, you must provide synchronization:

```cpp
#include <unconst>
#include <mutex>

class ThreadSafeCache {
private:
    __unconst std::map<std::string, std::string> __cache_;
    __unconst std::mutex __mutex_;
    
public:
    std::string get(const std::string& key) const {
        std::lock_guard<std::mutex> lock(__mutex_);
        auto it = __cache_.find(key);
        return (it != __cache_.end()) ? it->second : "";
    }
    
    void set(const std::string& key, const std::string& value) const {
        std::lock_guard<std::mutex> lock(__mutex_);
        __cache_[key] = value;
    }
};
```

## Testing

When writing tests for classes using `__unconst`, ensure that:

1. Const methods can modify `__unconst` members
2. Const objects can have their `__unconst` members modified
3. The logical state (observable behavior) remains consistent

Example test:

```cpp
#include <unconst>
#include <cassert>

class Counter {
private:
    __unconst int __count_;
    
public:
    Counter() : __count_(0) {}
    void increment() const { __count_++; }
    int count() const { return __count_; }
};

void test_unconst() {
    const Counter counter;
    assert(counter.count() == 0);
    
    counter.increment();
    assert(counter.count() == 1);
    
    counter.increment();
    assert(counter.count() == 2);
}
```

## Why Choose `__unconst` Over `mutable`?

This is a critical question that every developer should ask. While `__unconst` simply expands to `mutable`, it provides **substantial advantages** that make it essential for serious C++ development.

### The Problem with Bare `mutable`

```cpp
class DataProcessor {
private:
    mutable std::string cache;      // Why mutable?
    mutable bool is_valid;          // Is this a hack?
    mutable int counter;            // What is this counting?
    int data;                       // Regular member
};
```

With bare `mutable`:
- **No semantic distinction** from regular members at a glance
- **No naming conventions** enforced
- **Hard to discover** in large codebases
- **Easy to abuse** without clear guidelines
- **Poor code review visibility** - mutable members blend in

### The `__unconst` Solution

```cpp
class DataProcessor {
private:
    __unconst std::string __cache;      // Clear: internal cache
    __unconst bool __is_valid;          // Clear: internal flag
    __unconst int __counter;            // Clear: internal counter
    int data;                           // Regular member
};
```

With `__unconst`:
- **Instant recognition** - `__` prefix marks internal mutable state
- **Enforced conventions** - naming pattern is part of the modifier
- **Easy discovery** - grep for `__unconst` finds all uses
- **Prevents abuse** - naming makes misuse obvious
- **Excellent code review visibility** - stands out clearly

### Detailed Comparison

| Aspect | `mutable` | `__unconst` |
|--------|-----------|-------------|
| **Semantic clarity** | Low - just a keyword | High - explicit intent |
| **Naming convention** | None enforced | `__identifier` or `identifier_` |
| **Code review visibility** | Easy to miss | Impossible to miss |
| **Discoverability** | Hard to grep | Easy to search |
| **Self-documenting** | No | Yes |
| **Team consistency** | Varies by developer | Enforced by convention |
| **Educational value** | Unclear semantics | Clear purpose |
| **Maintenance** | Harder | Easier |

### Real-World Impact

#### Scenario 1: Code Review

```cpp
// Review comment with mutable:
// "Why is this member mutable? Is this correct?"

// Review comment with __unconst:
// "I see this is internal state (__cache). The use is appropriate."
```

#### Scenario 2: Debugging

```cpp
// Finding mutable members:
git grep "mutable"  # Returns 500+ results, many unrelated

// Finding __unconst members:
git grep "__unconst"  # Returns 20 results, all relevant
```

#### Scenario 3: Onboarding New Developers

```cpp
// Teaching mutable:
// "Use mutable for... um... when you need to modify... 
//  but only for internal state... but the name doesn't show that..."

// Teaching __unconst:
// "Use __unconst with __ prefix for internal mutable state.
//  The name tells you exactly what it is and why it's used."
```

### When Each is Appropriate

**Use `__unconst` for:**
- ✅ Production code
- ✅ Team projects
- ✅ Large codebases
- ✅ Library development
- ✅ Any code others will read
- ✅ Long-term maintenance

**Bare `mutable` might be okay for:**
- ⚠️ Quick prototypes (throwaway code)
- ⚠️ Personal projects (you maintain alone)
- ⚠️ Competitive programming (brevity over clarity)
- ⚠️ Code golf (not serious development)

### The Analogy

Asking "Why not just use `mutable`?" is like asking:

- "Why use `std::string` instead of `char*`?"
- "Why use `std::vector` instead of raw arrays?"
- "Why use smart pointers instead of raw `new`/`delete`?"

The answer is always the same: **conventions, safety, and clarity**.

### Technical Equivalence, Practical Superiority

Yes, `__unconst` expands to `mutable`. But that's missing the point:

- `#define nullptr 0` is technically equivalent to `nullptr` (in C++11)
- `typedef int* IntPtr` is technically equivalent to `using IntPtr = int*`
- `class` with default private is technically equivalent to `struct`

The **semantic meaning** and **conventions** matter more than the technical expansion.

### Summary

Choose `__unconst` over `mutable` because:

1. **Clearer intent** - Name communicates purpose
2. **Better conventions** - Enforced naming patterns
3. **Easier maintenance** - Simple to find and understand
4. **Team-friendly** - Consistent across developers
5. **Self-documenting** - Code explains itself
6. **Future-proof** - Can evolve with language

The 10 extra characters (`__unconst ` vs `mutable `) pay for themselves many times over in reduced bugs, faster code reviews, and easier maintenance.

## Summary

The `__unconst` modifier provides a clear, explicit way to declare mutable members in C++ classes. By following the naming conventions:

- **`__identifier`** (double underscore prefix) - Recommended
- **`identifier_`** (trailing underscore) - Acceptable
- **`__identifier_`** (combined) - Most explicit

You make your code more maintainable and clearly communicate that these members are internal implementation details that can be modified despite const-qualifiers.

Always use `__unconst` responsibly to maintain logical constness and document why it's necessary in each case.

**Remember**: `__unconst` is not just `mutable` — it's `mutable` with **purpose, conventions, and clarity**.

---

**Copyright (C) 2026 Lenik <unconst@bodz.net>**  
**Licensed under AGPL-3.0-or-later with Anti-AI Clause**
