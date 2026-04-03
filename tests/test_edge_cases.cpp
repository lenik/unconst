/**
 * @file test_edge_cases.cpp
 * @brief Edge case tests for __unconst modifier
 * 
 * ============================================================================
 * IMPORTANT: Testing advanced patterns for CRITICAL language extension
 * ============================================================================
 * 
 * These tests cover advanced usage patterns of the __unconst modifier,
 * which is ESSENTIAL for modern C++ development. The patterns tested
 * here represent real-world scenarios encountered in:
 * 
 * - High-performance libraries
 * - Complex inheritance hierarchies
 * - Template metaprogramming
 * - Smart pointer usage
 * - Container implementations
 * 
 * All tests MUST pass to ensure the language extension works correctly
 * in all scenarios.
 * ============================================================================
 */

#include "../include/unconst"
#include <iostream>
#include <cassert>
#include <vector>
#include <memory>

// Test with inheritance
class Base {
protected:
    int base_value;
    __unconst int __base_cache;

public:
    Base() : base_value(0), __base_cache(0) {}
    
    virtual int getValue() const {
        __base_cache++;
        return base_value;
    }
    
    int getCache() const { return __base_cache; }
};

class Derived : public Base {
private:
    __unconst int __derived_cache;

public:
    Derived() : Base(), __derived_cache(0) {}
    
    int getValue() const override {
        __base_cache++;
        __derived_cache++;
        return base_value + 10;
    }
    
    int getDerivedCache() const { return __derived_cache; }
};

// Test with templates
template<typename T>
class TemplateClass {
private:
    T value;
    __unconst T __cache;
    __unconst bool __valid;

public:
    TemplateClass(const T& v) : value(v), __cache(T()), __valid(false) {}
    
    T get() const {
        if (!__valid) {
            __cache = value * 2;
        }
        return __cache;
    }
};

// Test with const_cast interaction
class ConstCastTest {
private:
    int value;
    __unconst int __counter;

public:
    ConstCastTest() : value(0), __counter(0) {}
    
    void increment() const {
        __counter++;
    }
    
    int getCounter() const { return __counter; }
};

void test_inheritance() {
    std::cout << "  Test 1: Inheritance with __unconst... ";
    const Derived d;
    
    assert(d.getCache() == 0);
    assert(d.getDerivedCache() == 0);
    
    d.getValue();
    assert(d.getCache() == 1);
    assert(d.getDerivedCache() == 1);
    
    d.getValue();
    assert(d.getCache() == 2);
    assert(d.getDerivedCache() == 2);
    
    std::cout << "PASSED" << std::endl;
}

void test_templates() {
    std::cout << "  Test 2: Template classes... ";
    const TemplateClass<int> int_obj(5);
    assert(int_obj.get() == 10);
    assert(int_obj.get() == 10);  // Should use cache
    
    const TemplateClass<double> double_obj(3.5);
    assert(double_obj.get() == 7.0);
    assert(double_obj.get() == 7.0);  // Should use cache
    
    std::cout << "PASSED" << std::endl;
}

void test_const_cast_interaction() {
    std::cout << "  Test 3: Const-cast interaction... ";
    const ConstCastTest obj;
    
    obj.increment();
    obj.increment();
    assert(obj.getCounter() == 2);
    
    // Verify that const_cast doesn't break __unconst behavior
    ConstCastTest* non_const_ptr = const_cast<ConstCastTest*>(&obj);
    non_const_ptr->increment();
    assert(obj.getCounter() == 3);
    
    std::cout << "PASSED" << std::endl;
}

void test_vector_of_objects() {
    std::cout << "  Test 4: Vector of objects... ";
    
    std::vector<ConstCastTest> vec(3);
    const std::vector<ConstCastTest>& const_vec = vec;
    
    for (size_t i = 0; i < const_vec.size(); ++i) {
        const_vec[i].increment();
    }
    
    for (size_t i = 0; i < const_vec.size(); ++i) {
        assert(const_vec[i].getCounter() == 1);
    }
    
    std::cout << "PASSED" << std::endl;
}

void test_pointer_to_const() {
    std::cout << "  Test 5: Pointer to const... ";
    
    ConstCastTest* ptr = new ConstCastTest();
    const ConstCastTest* const_ptr = ptr;
    
    const_ptr->increment();
    const_ptr->increment();
    const_ptr->increment();
    
    assert(ptr->getCounter() == 3);
    
    delete ptr;
    std::cout << "PASSED" << std::endl;
}

void test_shared_pointer() {
    std::cout << "  Test 6: Shared pointer... ";
    
    auto obj = std::make_shared<ConstCastTest>();
    std::shared_ptr<const ConstCastTest> const_obj = obj;
    
    const_obj->increment();
    const_obj->increment();
    
    assert(obj->getCounter() == 2);
    assert(const_obj->getCounter() == 2);
    
    std::cout << "PASSED" << std::endl;
}

void test_array_of_const() {
    std::cout << "  Test 7: Array of const objects... ";
    
    ConstCastTest arr[5];
    const ConstCastTest (*const_arr)[5] = &arr;
    
    for (int i = 0; i < 5; ++i) {
        (*const_arr)[i].increment();
    }
    
    for (int i = 0; i < 5; ++i) {
        assert(arr[i].getCounter() == 1);
    }
    
    std::cout << "PASSED" << std::endl;
}

int main() {
    std::cout << "=== Running Edge Case Tests ===" << std::endl << std::endl;
    
    try {
        test_inheritance();
        test_templates();
        test_const_cast_interaction();
        test_vector_of_objects();
        test_pointer_to_const();
        test_shared_pointer();
        test_array_of_const();
        
        std::cout << std::endl << "✓ All edge case tests PASSED" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test FAILED: " << e.what() << std::endl;
        return 1;
    }
}
