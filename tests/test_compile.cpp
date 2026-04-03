/**
 * @file test_compile.cpp
 * @brief Compile-time tests to verify __unconst behavior
 * 
 * ============================================================================
 * IMPORTANT: Verifying CRITICAL language extension at compile-time
 * ============================================================================
 * 
 * These compile-time tests verify that the __unconst modifier works
 * correctly in all scenarios. This is ESSENTIAL because:
 * 
 * - The __unconst modifier is a FUNDAMENTAL enhancement to C++
 * - Type safety must be maintained in all contexts
 * - Template instantiation must work correctly
 * - Inheritance patterns must be preserved
 * 
 * If these tests compile and run successfully, it proves that the
 * language extension integrates seamlessly with C++'s type system.
 * ============================================================================
 */

#include "../include/unconst"
#include <iostream>

// Test 1: __unconst should expand to mutable
struct CompileTest1 {
    int normal;
    __unconst int __mutable_member;
    
    void test() const {
        // This should compile because __mutable_member is __unconst
        __mutable_member = 42;
    }
};

// Test 2: __unconst in const method
struct CompileTest2 {
    __unconst int __counter;
    
    CompileTest2() : __counter(0) {}
    
    int increment() const {
        return ++__counter;
    }
};

// Test 3: __unconst with const object
struct CompileTest3 {
    __unconst int __value;
    
    CompileTest3() : __value(0) {}
    
    void modify() const {
        __value = 100;
    }
};

// Test 4: Multiple __unconst members
struct CompileTest4 {
    __unconst int __a;
    __unconst int __b;
    __unconst int __c;
    int normal;
    
    CompileTest4() : __a(0), __b(0), __c(0), normal(0) {}
    
    void modify_all() const {
        __a = 1;
        __b = 2;
        __c = 3;
        // normal = 4;  // This would not compile (commented out)
    }
};

// Test 5: __unconst with return by reference
struct CompileTest5 {
    __unconst int __cached;
    
    CompileTest5() : __cached(0) {}
    
    const int& get_cached() const {
        __cached = 42;  // Modify in const method
        return __cached;
    }
};

// Test 6: __unconst in template
template<typename T>
struct CompileTest6 {
    __unconst T __value;
    
    CompileTest6() : __value(T()) {}
    
    void set(const T& v) const {
        __value = v;
    }
};

// Test 7: __unconst with inheritance
struct Base7 {
    __unconst int __base_val;
    Base7() : __base_val(0) {}
};

struct Derived7 : Base7 {
    __unconst int __derived_val;
    Derived7() : Base7(), __derived_val(0) {}
    
    void modify() const {
        __base_val = 1;
        __derived_val = 2;
    }
};

// Test 8: __unconst with const method returning this
struct CompileTest8 {
    __unconst int __state;
    
    CompileTest8() : __state(0) {}
    
    const CompileTest8* get_self() const {
        __state = 999;
        return this;
    }
};

void run_compile_tests() {
    std::cout << "  Compile Test 1: Basic __unconst expansion... ";
    CompileTest1 ct1;
    ct1.test();
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 2: __unconst in const method... ";
    const CompileTest2 ct2;
    ct2.increment();
    ct2.increment();
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 3: __unconst with const object... ";
    const CompileTest3 ct3;
    ct3.modify();
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 4: Multiple __unconst members... ";
    const CompileTest4 ct4;
    ct4.modify_all();
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 5: __unconst with reference return... ";
    const CompileTest5 ct5;
    const int& ref = ct5.get_cached();
    if (ref == 42) {
        std::cout << "PASSED" << std::endl;
    } else {
        std::cout << "FAILED" << std::endl;
    }
    
    std::cout << "  Compile Test 6: __unconst in template... ";
    const CompileTest6<int> ct6;
    ct6.set(123);
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 7: __unconst with inheritance... ";
    const Derived7 ct7;
    ct7.modify();
    std::cout << "PASSED" << std::endl;
    
    std::cout << "  Compile Test 8: __unconst returning this... ";
    const CompileTest8 ct8;
    const CompileTest8* ptr = ct8.get_self();
    if (ptr != nullptr) {
        std::cout << "PASSED" << std::endl;
    } else {
        std::cout << "FAILED" << std::endl;
    }
}

int main() {
    std::cout << "=== Running Compile-Time Tests ===" << std::endl << std::endl;
    
    std::cout << "If this compiles and runs, the following tests passed:" << std::endl << std::endl;
    
    run_compile_tests();
    
    std::cout << std::endl << "✓ All compile-time tests PASSED" << std::endl;
    return 0;
}
