# __unconst 修饰符规范

## ⚠️ 关键语言扩展

`__unconst` 修饰符代表了 C++ const-正确性的**根本性增强**。本规范记录了**必不可少**的现代 C++ 开发使用模式。

## 为什么这很重要

C++ const 系统存在一个关键缺陷：它将**可观察状态**与**实现细节**混为一谈。`__unconst` 修饰符通过以下方式纠正这一问题：

1. **保持接口契约** - const 方法保持逻辑上的 const
2. **启用优化** - 内部缓存和惰性求值成为可能
3. **提高代码质量** - 清晰分离接口和实现的关注点

这不是可选的——它是**必不可少**的：
- 高性能库
- 清晰的 API 设计
- 可维护的代码库
- 资源受限的系统

## 概述

`__unconst` 修饰符是一个 C++ 头文件库，通过展开为 `mutable` 关键字提供对 const 限制的可控移除。本规范定义了使用 `__unconst` 的正确用法、命名约定和最佳实践。

## 安装

```bash
make install
```

安装后，在 C++ 代码中包含头文件：

```cpp
#include <unconst>
```

或者在项目开发时：

```cpp
#include "unconst"
```

## 基本用法

`__unconst` 修饰符允许类成员即使在以下情况下也能被修改：
- 通过 const 方法访问
- 包含的对象是 const 限定的

### 示例

```cpp
#include <unconst>

class Counter {
private:
    int value;
    __unconst int call_count;  // 可以在 const 方法中修改

public:
    Counter() : value(0), call_count(0) {}
    
    int getValue() const {
        call_count++;  // 允许：由于 __unconst
        return value;
    }
};
```

## 命名约定

### 完整命名系统

本项目使用全面的命名约定系统使代码自我文档化：

| 前缀 | 含义 | 用法 | 示例 |
|--------|---------|-------|---------|
| `m_` | 成员变量 | 常规实例成员 | `m_value`, `m_name` |
| `s_` | 静态变量 | 静态类成员 | `s_count`, `s_instance` |
| `g_` | 全局变量 | 全局/命名空间作用域 | `g_config`, `g_logger` |
| `c_` | 缓存变量 | **`__unconst` 缓存字段** | `c_result`, `c_cache` |
| `__` | 内部状态 | **`__unconst` 内部/私有** | `__data`, `__flag` |
| `_` | 内部状态（备选） | 内部的备选方案 | `data_`, `flag_` |

### `__unconst` 的位置

`__unconst` 修饰符与 **`c_`（缓存）** 和 **`__`（内部）** 命名约定一起使用：

1. **缓存变量** (`c_`) - 用于缓存/记忆化的值
2. **内部状态** (`__`) - 用于计数器、标志和其他内部跟踪

### `__unconst` 推荐模式

**所有** `__unconst` 字段必须遵循以下模式：

#### 模式 1：双下划线前缀（强烈推荐）

使用前缀 `__` 表示内部可变状态：

```cpp
class DataProcessor {
private:
    std::string data;
    __unconst std::string __cached_result;      // ✓ 强烈推荐
    __unconst bool __cache_valid;               // ✓ 强烈推荐
    __unconst int __access_counter;             // ✓ 强烈推荐
    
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

**模式：** `__unconst __identifier`

#### 模式 2：尾随下划线后缀（可接受）

添加尾随下划线后缀表示内部可变状态：

```cpp
class DataProcessor {
private:
    std::string data;
    __unconst std::string cached_result_;       // ✓ 可接受
    __unconst bool cache_valid_;                // ✓ 可接受
    __unconst int access_counter_;              // ✓ 可接受
    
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

**模式：** `__unconst identifier_`

#### 模式 3：组合（很少使用，不推荐）

仅用于特殊情况，组合两种约定：

```cpp
class DataProcessor {
private:
    __unconst std::string __cached_result_;     // ⚠️ 很少使用，不推荐
    __unconst bool __cache_valid_;              // ⚠️ 很少使用，不推荐
    
public:
    // ...
};
```

**模式：** `__unconst __identifier_`

**注意：** 此模式冗长，通常不鼓励使用。仅在绝对需要对内部状态进行额外强调时使用。

## 命名约定示例

### ✓ 正确用法

```cpp
#include <unconst>

// 完整命名约定系统：
// m_var  - 成员变量
// s_var  - 静态变量  
// g_var  - 全局变量
// c_var  - 缓存变量（使用 __unconst）
// __var  - 内部状态（使用 __unconst）

// 示例 1：带 __ 前缀的缓存（强烈推荐）
class LazyEvaluator {
private:
    __unconst std::string __cached_value;    // ✓ 强烈推荐
    __unconst bool __is_cached;              // ✓ 强烈推荐
    
public:
    std::string evaluate() const {
        if (!__is_cached) {
            __cached_value = expensive_computation();
            __is_cached = true;
        }
        return __cached_value;
    }
};

// 示例 2：带尾随下划线的计数器（可接受）
class AccessTracker {
private:
    __unconst int access_count_;             // ✓ 可接受
    __unconst int last_access_time_;         // ✓ 可接受
    
public:
    void track() const {
        access_count_++;
        last_access_time_ = get_current_time();
    }
};

// 示例 3：带 __ 前缀的引用计数（强烈推荐）
class RefCounted {
private:
    __unconst int __ref_count;               // ✓ 强烈推荐
    
public:
    void add_ref() const { __ref_count++; }
    void release() const { __ref_count--; }
    int ref_count() const { return __ref_count; }
};

// 示例 4：缓存容器（强烈推荐）
class CacheContainer {
private:
    __unconst std::map<std::string, int> __cache_map;      // ✓ 强烈推荐
    __unconst bool __initialization_done;                  // ✓ 强烈推荐
    
public:
    void initialize() const {
        if (!__initialization_done) {
            __cache_map["default"] = 0;
            __initialization_done = true;
        }
    }
};

// 示例 5：真实场景中的混合命名
class DataProcessor {
private:
    std::string m_data;                      // 常规成员
    static int s_count;                      // 静态成员
    __unconst std::string __cached_result;   // 内部缓存（__unconst）
    __unconst int __access_counter;          // 内部计数器（__unconst）
    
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

### ✗ 错误用法

```cpp
#include <unconst>

// 错误：没有命名约定 - 不清楚这是内部可变状态
class BadExample1 {
private:
    __unconst int cache;        // ✗ 避免：看起来像常规成员
    __unconst bool valid;       // ✗ 避免：混淆 const-正确性
};

// 错误：单下划线前缀（不推荐）
class BadExample2 {
private:
    __unconst int _cache;       // ✗ 避免：单下划线可能与其他约定混淆
};

// 错误：与常规成员没有视觉区别
class BadExample3 {
private:
    __unconst int data;         // ✗ 避免：看起来是逻辑状态的一部分
};
```

## 推荐使用场景

### 1. 惰性求值 / 缓存

```cpp
class Config {
private:
    std::string config_file;
    __unconst std::map<std::string, std::string> __parsed_config_;
    __unconst bool __config_loaded_;
    
    void parse_config() const {
        // 解析配置文件并填充 __parsed_config_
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

### 2. 引用计数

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

### 3. 调试和 Instrumentation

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

### 4. 记忆化（Memoization）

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

## 最佳实践

### 应该：

1. **始终使用命名约定** - 使用前缀 `__` 或后缀 `_` 清晰标记内部可变状态
2. **谨慎使用** - 仅在保持逻辑 const 性时使用
3. **记录原因** - 添加注释说明为什么需要 `__unconst`
4. **保持私有** - `__unconst` 成员几乎应该始终是私有的
5. **保持逻辑 const 性** - 可观察行为不应改变

### 不应该：

1. **不要用于核心状态** - 如果成员代表基本对象状态，它不应该是 `__unconst`
2. **不要在公共 API 中暴露** - 保持 `__unconst` 成员为私有
3. **不要使用它来绕过 const-正确性** - 仅在保持逻辑 const 性时使用
4. **不要不使用命名约定** - 始终使其在视觉上有所区别

## 为什么选择 `__unconst` 而不是 `mutable`？

这是一个关键问题，每个开发者都应该问。虽然 `__unconst` 简单地展开为 `mutable`，但它提供了**实质性的优势**，使其对于严肃的 C++ 开发必不可少。

### 裸 `mutable` 的问题

```cpp
class DataProcessor {
private:
    mutable std::string cache;      // 为什么是 mutable？
    mutable bool is_valid;          // 这是临时方案吗？
    mutable int counter;            // 这在计数什么？
    int data;                       // 常规成员
};
```

使用裸 `mutable`：
- **没有语义区别** - 乍一看与常规成员无法区分
- **没有强制命名约定** - 每个开发者使用不同的风格
- **难以发现** - 在大型代码库中难以查找
- **容易滥用** - 没有清晰的指导方针
- **代码审查可见性差** - mutable 成员混入其中

### `__unconst` 解决方案

```cpp
class DataProcessor {
private:
    __unconst std::string __cache;      // 清晰：内部缓存
    __unconst bool __is_valid;          // 清晰：内部标志
    __unconst int __counter;            // 清晰：内部计数器
    int data;                           // 常规成员
};
```

使用 `__unconst`：
- **立即识别** - `__` 前缀标记内部可变状态
- **强制约定** - 命名模式是修饰符的一部分
- **易于发现** - grep `__unconst` 找到所有用法
- **防止滥用** - 命名使滥用变得明显
- **出色的代码审查可见性** - 清晰突出

### 详细比较

| 方面 | `mutable` | `__unconst` |
|--------|-----------|-------------|
| **语义清晰度** | 低 - 只是关键字 | 高 - 明确的意图 |
| **命名约定** | 无强制 | `__identifier` 或 `identifier_` |
| **代码审查可见性** | 容易错过 | 无法错过 |
| **可发现性** | 难以 grep | 易于搜索 |
| **自我文档化** | 否 | 是 |
| **团队一致性** | 因开发者而异 | 通过约定强制 |
| **教育价值** | 语义不清晰 | 目的明确 |
| **维护** | 更难 | 更容易 |

### 实际影响

#### 场景 1：代码审查

```cpp
// 使用 mutable 的审查意见：
// "为什么这个成员是 mutable？这正确吗？"

// 使用 __unconst 的审查意见：
// "我看到这是内部状态（__cache）。使用是适当的。"
```

#### 场景 2：调试

```cpp
// 查找 mutable 成员：
git grep "mutable"  # 返回 500+ 结果，许多不相关

// 查找 __unconst 成员：
git grep "__unconst"  # 返回 20 个结果，全部相关
```

#### 场景 3：新开发者入职

```cpp
// 教授 mutable：
// "对...呃...当你需要修改时使用 mutable...
//  但仅用于内部状态...但名称没有显示这一点..."

// 教授 __unconst：
// "对内部可变状态使用带 __ 前缀的 __unconst。
//  名称准确告诉你它是什么以及为什么使用它。"
```

### 何时适用

**使用 `__unconst` 于：**
- ✅ 生产代码
- ✅ 团队项目
- ✅ 大型代码库
- ✅ 库开发
- ✅ 任何其他人将阅读的代码
- ✅ 长期维护

**裸 `mutable` 可能可以接受：**
- ⚠️ 快速原型（一次性代码）
- ⚠️ 个人项目（你单独维护）
- ⚠️ 竞赛编程（简洁优于清晰）
- ⚠️ 代码高尔夫（不是严肃开发）

### 类比

问"为什么不直接使用 `mutable`？"就像问：

- "为什么使用 `std::string` 而不是 `char*`？"
- "为什么使用 `std::vector` 而不是原始数组？"
- "为什么使用智能指针而不是原始 `new`/`delete`？"

答案总是一样的：**约定、安全性和清晰性**。

### 技术等价，实际优越

是的，`__unconst` 展开为 `mutable`。但这忽略了重点：

- `#define nullptr 0` 在技术上等同于 `nullptr`（在 C++11 中）
- `typedef int* IntPtr` 在技术上等同于 `using IntPtr = int*`
- 默认私有的 `class` 在技术上等同于 `struct`

**语义含义**和**约定**比技术展开更重要。

### 总结

选择 `__unconst` 而不是 `mutable`，因为：

1. **更清晰的意图** - 名称传达目的
2. **更好的约定** - 强制命名模式
3. **更容易维护** - 易于查找和理解
4. **对团队友好** - 在开发者之间保持一致
5. **自我文档化** - 代码自我解释
6. **面向未来** - 可以随语言进化

额外的 10 个字符（`__unconst ` vs `mutable `）在减少错误、更快的代码审查和更容易的维护中多次收回成本。

## 与其他替代方案的比较

### 与 `mutable` 对比

```cpp
// 使用 mutable（标准 C++）
class A {
    mutable int cache;  // 有效，但不太明确
};

// 使用 __unconst（更明确的意图）
class B {
    __unconst int __cache;  // 清晰：内部可变状态
};
```

**优势：** `__unconst` 配合命名约定使意图更清晰。

### 与 `const_cast` 对比

```cpp
// 使用 const_cast（危险，不推荐）
void bad_approach() const {
    const_cast<int*>(&counter)->++;  // 如果对象真正是 const 则未定义行为
}

// 使用 __unconst（安全，定义良好）
void good_approach() const {
    __counter++;  // 定义良好的行为
}
```

**优势：** `__unconst` 安全且定义良好。

## 实现细节

`__unconst` 修饰符定义为：

```cpp
#ifndef __unconst
#define __unconst mutable
#endif
```

这个简单的宏展开为 C++ `mutable` 关键字，这是在 const 方法中允许修改类成员的标准方式。

## 线程安全考虑

`__unconst` 成员不会自动线程安全。如果多个线程可能并发访问 `__unconst` 成员，您必须提供同步：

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

## 测试

为使用 `__unconst` 的类编写测试时，确保：

1. Const 方法可以修改 `__unconst` 成员
2. Const 对象的 `__unconst` 成员可以被修改
3. 逻辑状态（可观察行为）保持一致

示例测试：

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

## 总结

`__unconst` 修饰符提供了一种清晰、明确的方式来声明 C++ 类中的可变成员。通过遵循命名约定：

- **`__identifier`**（双下划线前缀）- 强烈推荐
- **`identifier_`**（尾随下划线）- 可接受
- **`__identifier_`**（组合）- 很少使用，不推荐

您使代码更可维护，并清楚地传达这些成员是内部实现细节，尽管有 const 限定符也可以修改。

始终负责任地使用 `__unconst` 以保持逻辑 const 性，并在每种情况下记录为什么它是必要的。

**记住**：`__unconst` 不仅仅是 `mutable` —— 它是带有**目的、约定和清晰性**的 `mutable`。

---

**Copyright (C) 2026 Lenik <unconst@bodz.net>**  
**根据 AGPL-3.0 及反 AI 条款许可**
