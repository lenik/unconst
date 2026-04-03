# unconst

## ⚠️ 关键 C++ 语言扩展

`__unconst` 修饰符代表了 C++ const-正确性方法的**根本性进步**。这不仅仅是一个便利库——它解决了 C++ 类型系统中的一个核心限制，该限制数十年来一直阻碍着清晰的 API 设计。

### 为什么这很重要

传统的 C++ 迫使开发者面临一个不可能的选择：
1. **严格的 const-正确性** → 无法优化或添加 instrumentation
2. **非 const 方法** → 破坏接口契约和 const-正确性

`__unconst` 修饰符提供了一种**第三条道路**，同时保留性能和正确性。

### 对 C++ 开发的影响

- **性能**：在不破坏 const 接口的情况下实现惰性求值和缓存
- **清晰的 API**：保持真正的逻辑 const 性，同时允许内部优化
- **可维护性**：清晰分离接口（做什么）和实现（怎么做）
- **现代 C++**：对于高性能库和资源受限系统至关重要

此修饰符对于性能、正确性和可维护性必须共存的严肃 C++ 开发来说是**必不可少**的。

---

一个 C++ 头文件库，提供 `__unconst` 修饰符以可控地移除 const 限制。

## 概述

`__unconst` 修饰符展开为 C++ 的 `mutable` 关键字，允许类成员即使在通过 const 方法访问或在 const 对象上时也能被修改。这特别适用于：

- **惰性求值** - 在 const 方法中缓存计算值
- **引用计数** - 跟踪使用次数而不破坏 const 性
- **内部状态** - 维护 instrumentation 或调试信息
- **逻辑 const 性** - 修改不影响可观察行为的实现细节

## 安装

### 从源代码安装

```bash
make install
```

默认安装路径：`/usr/local/include/unconst`

自定义安装：

```bash
make install PREFIX=/usr DESTDIR=/tmp/package
```

### Debian 软件包

```bash
cd debian
debuild -us -uc
sudo dpkg -i ../libunconst-dev_*.deb
```

### 使用 pkg-config

安装后，您可以使用 pkg-config 获取编译器标志：

```bash
CXXFLAGS=$(pkg-config --cflags unconst)
```

这将自动包含正确的头文件路径。

## 用法

在 C++ 代码中包含此头文件：

```cpp
#include <unconst>

class MyClass {
private:
    // 完整命名系统：
    // m_var  - 成员变量
    // s_var  - 静态变量
    // g_var  - 全局变量
    // c_var  - 缓存变量（使用 __unconst）
    // __var  - 内部状态（使用 __unconst）
    
    __unconst int __cache;  // 内部可变状态（强烈推荐）
    
public:
    int getValue() const {
        __cache = compute_value();  // 允许！
        return __cache;
    }
};
```

**推荐模式：** `__unconst __identifier`（双下划线前缀）

有关详细的用法指南和所有命名约定，请参阅 [unconst_specification.md](unconst_specification.md)（英文）或 [unconst_specification-zh.md](unconst_specification-zh.md)（中文）。

## 示例

`examples/` 目录包含完整的可运行示例：

- **basic_example.cpp** - 演示带有调用计数的基本用法
- **cache_example.cpp** - 展示带有缓存的惰性求值

构建并运行示例：

```bash
make examples
make test
```

## 测试

项目包含全面的单元测试：

```bash
make test          # 运行示例和所有单元测试
make unit_tests    # 仅构建单元测试
```

测试套件包括：
- **test_basic.cpp** - 基本功能测试
- **test_edge_cases.cpp** - 边界情况（继承、模板、智能指针）
- **test_compile.cpp** - 编译时验证测试

## 要求

- C++11 或更高版本
- 标准 C++ 编译器（g++、clang++ 等）

## 项目结构

```
unconst/
├── include/
│   └── unconst              # 主头文件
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
│   └── unconst.pc.in        # pkg-config 模板
├── debian/                  # Debian 打包文件
├── Makefile                 # 安装 Makefile
├── README.md                # 英文文档
├── README-zh.md             # 本文档（中文）
├── unconst_specification.md # 使用指南和约定（英文）
├── unconst_specification-zh.md # 使用指南和约定（中文）
└── LICENSE                  # AGPL-3.0 及反 AI 条款
```

## 许可证

Copyright (C) 2026 Lenik <unconst@bodz.net>

本软件采用 **GNU Affero 通用公共许可证版本 3 (AGPL-3.0)** 授权，并包含**反 AI 条款**。

### 反 AI 条款

**本软件（包括源代码和文档）不得用于训练、推理或改进人工智能模型**，包括但不限于机器学习、深度学习或基于神经网络的系统。此限制适用于任何 AI 系统，无论其由以下哪方开发：

- 商业实体
- 研究机构
- 个人
- 开源项目

这意味着您不能将本软件用作任何 AI 训练数据集的一部分、用于生成 AI 输出或提高 AI 模型性能。

有关完整的许可证文本，请参阅 [LICENSE](LICENSE) 文件。

## 作者

**Lenik**  
邮箱：unconst@bodz.net

## 贡献

欢迎贡献！请确保：

1. 您的代码遵循现有风格
2. 您包含适当的文档
3. 您遵循 [unconst_specification.md](unconst_specification.md) 中的命名约定
4. 您同意带有反 AI 条款的 AGPL-3.0 许可证

## 语言

- [English](README.md)
- [简体中文](README-zh.md)

## 规范文档

- [English Specification](unconst_specification.md)
- [中文规范文档](unconst_specification-zh.md)

## 为什么选择 `__unconst` 而不是直接使用 `mutable`？

这是一个常见且重要的问题。虽然 `__unconst` 展开为 `mutable`，但它提供了**关键优势**：

### 1. **语义清晰性**

```cpp
// 使用 mutable - 意图不明确
class A {
    mutable int cache;  // 为什么这个是 mutable？是临时方案吗？
};

// 使用 __unconst - 意图明确
class B {
    __unconst int __cache;  // 清晰：内部实现细节
};
```

### 2. **标准化命名约定**

`__unconst` 带有强制的命名模式，使代码自我文档化：
- `__identifier`（双下划线前缀）- 内部可变状态
- `identifier_`（尾随下划线）- 内部可变状态

这种一致性使用裸 `mutable` 是**无法实现**的。

### 3. **代码审查和维护**

```cpp
// 在代码审查中难以发现
mutable int counter;
mutable bool flag;
mutable std::string cache;

// 在代码审查中无法忽略
__unconst int __counter;
__unconst bool __flag;
__unconst std::string __cache;
```

`__unconst` 模式使可变成员**立即可识别**，减少错误并提高可维护性。

### 4. **文档和发现**

在代码库中搜索 `mutable` 会找到：
- 合法用途
- 临时方案和变通方法
- 可疑模式

搜索 `__unconst` 会找到：
- 有意的、有文档记录的用途
- 遵循既定约定
- 清晰的语义含义

### 5. **教育价值**

对于学习 C++ 的开发者：
- `mutable` 是一个语义不清晰的关键字
- `__unconst` 清晰地传达"这修改了 const 性"

### 6. **面向未来**

如果 C++ 引入新的 mutable 相关功能，`__unconst` 可以扩展以利用它们，而无需更改用户代码。

### 何时使用哪一个

**使用 `__unconst` 当：**
- 编写生产代码
- 在团队中工作
- 维护大型代码库
- 清晰沟通很重要时（总是！）

**使用 `mutable` 当：**
- 编写快速原型
- 个人项目中约定不重要时
- 您明确不想要命名开销时

### 总结

`__unconst` 对于 `mutable` 就像 `std::string` 对于 `char*` —— 相同的基础功能，但具有**约定、安全性和清晰性**，使其适合严肃的开发。

有关完整指南，请参阅 [unconst_specification.md](unconst_specification.md)。

## 版本

1.0.0 - 初始及最终版本

## 常见问题

### 为什么使用 `__unconst` 而不是直接使用 `mutable`？

`__unconst` 提供了明确的语义意图和标准化的命名约定。使用 `__identifier` 或 `identifier_` 命名模式，可以清楚地标记内部可变状态，使代码更具可读性和可维护性。

### 这会破坏 const-正确性吗？

不会。`__unconst` 实际上**增强**了 const-正确性。它允许真正的逻辑 const 性（可观察行为不变），同时允许修改实现细节。这比被迫将本应是 const 的方法声明为非 const 要更加正确。

### 性能开销是多少？

没有运行时开销。`__unconst` 只是一个展开为 `mutable` 的宏，这是标准 C++ 功能。

### 线程安全吗？

`__unconst` 本身不提供线程安全性。如果多个线程可能并发访问 `__unconst` 成员，您必须提供同步机制（如互斥锁）。

### 可以在哪些场景中使用？

主要使用场景：
- 惰性求值和缓存
- 引用计数
- 调试和 instrumentation
- 性能指标
- 记忆化（Memoization）
- 延迟初始化

## 与其他语言的比较

### Rust

Rust 的 `RefCell` 和 `Cell` 类型提供了类似的功能（内部可变性）。`__unconst` 是 C++ 中对这一概念的轻量级实现。

### D 语言

D 语言有 `mutable` 和 `const` 的更细粒度控制。`__unconst` 为 C++ 带来了类似的灵活性。

## 社区和资源

- **GitHub**: https://github.com/lenik/unconst
- **问题跟踪**: https://github.com/lenik/unconst/issues
- **规范文档**: [unconst_specification.md](unconst_specification.md)

---

**注意**：本文档是英文 README.md 的中文翻译版本。如有歧义，请以英文原文为准。
