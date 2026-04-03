/**
 * @file test_basic.cpp
 * @brief Basic functionality tests for __unconst modifier
 * 
 * ============================================================================
 * IMPORTANT: Testing a CRITICAL C++ language extension
 * ============================================================================
 * 
 * These tests verify the __unconst modifier, which is a FUNDAMENTAL
 * enhancement to C++ const-correctness. The patterns tested here are
 * ESSENTIAL for modern C++ development.
 * 
 * Test coverage includes:
 * - Basic mutable functionality (core language feature)
 * - Cache patterns (critical for performance)
 * - Reference counting (essential for resource management)
 * - Const object modification (maintains logical constness)
 * - Multiple __unconst members (complex real-world scenarios)
 * 
 * All tests MUST pass to ensure the language extension works correctly.
 * ============================================================================
 */

#include "../include/unconst"
#include <iostream>
#include <cassert>
#include <string>

// Test counter class
class TestCounter {
private:
    int value;
    __unconst int __call_count;

public:
    TestCounter() : value(0), __call_count(0) {}
    
    int getValue() const {
        __call_count++;
        return value;
    }
    
    int getCallCount() const {
        return __call_count;
    }
    
    void increment() {
        value++;
    }
};

// Test cache class
class TestCache {
private:
    std::string data;
    __unconst std::string __cached;
    __unconst bool __cache_valid;

public:
    TestCache(const std::string& input) 
        : data(input), __cached(""), __cache_valid(false) {}
    
    std::string get() const {
        if (!__cache_valid) {
            __cached = "cached:" + data;
            __cache_valid = true;
        }
        return __cached;
    }
    
    void setData(const std::string& new_data) {
        data = new_data;
        __cache_valid = false;
    }
};

// Test reference counting
class TestRefCount {
private:
    std::string data;
    __unconst int __ref_count;

public:
    TestRefCount(const std::string& d) : data(d), __ref_count(0) {}
    
    void addRef() const {
        __ref_count++;
    }
    
    void release() const {
        __ref_count--;
    }
    
    int getRefCount() const {
        return __ref_count;
    }
    
    const std::string& getData() const {
        return data;
    }
};

void test_basic_mutable() {
    std::cout << "  Test 1: Basic mutable functionality... ";
    TestCounter counter;
    const TestCounter& const_ref = counter;
    
    assert(counter.getCallCount() == 0);
    const_ref.getValue();
    assert(counter.getCallCount() == 1);
    const_ref.getValue();
    const_ref.getValue();
    assert(counter.getCallCount() == 3);
    
    std::cout << "PASSED" << std::endl;
}

void test_cache_pattern() {
    std::cout << "  Test 2: Cache pattern... ";
    TestCache cache("test");
    const TestCache& const_cache = cache;
    
    std::string result1 = const_cache.get();
    assert(result1 == "cached:test");
    
    std::string result2 = const_cache.get();
    assert(result2 == "cached:test");
    
    cache.setData("new");
    std::string result3 = const_cache.get();
    assert(result3 == "cached:new");
    
    std::cout << "PASSED" << std::endl;
}

void test_reference_counting() {
    std::cout << "  Test 3: Reference counting... ";
    TestRefCount obj("data");
    const TestRefCount& const_obj = obj;
    
    assert(const_obj.getRefCount() == 0);
    
    const_obj.addRef();
    assert(const_obj.getRefCount() == 1);
    
    const_obj.addRef();
    const_obj.addRef();
    assert(const_obj.getRefCount() == 3);
    
    const_obj.release();
    assert(const_obj.getRefCount() == 2);
    
    std::cout << "PASSED" << std::endl;
}

void test_const_object_modification() {
    std::cout << "  Test 4: Const object modification... ";
    const TestCounter counter;
    
    assert(counter.getCallCount() == 0);
    counter.getValue();
    assert(counter.getCallCount() == 1);
    counter.getValue();
    assert(counter.getCallCount() == 2);
    
    std::cout << "PASSED" << std::endl;
}

void test_multiple_unconst_members() {
    std::cout << "  Test 5: Multiple __unconst members... ";
    
    class MultiUnconst {
    private:
        int data;
        __unconst int __counter1;
        __unconst int __counter2;
        __unconst bool __flag;
        
    public:
        MultiUnconst() : data(0), __counter1(0), __counter2(0), __flag(false) {}
        
        void operate() const {
            __counter1++;
            __counter2 += 2;
            __flag = !__flag;
        }
        
        int getCounter1() const { return __counter1; }
        int getCounter2() const { return __counter2; }
        bool getFlag() const { return __flag; }
    };
    
    const MultiUnconst obj;
    assert(obj.getCounter1() == 0);
    assert(obj.getCounter2() == 0);
    assert(obj.getFlag() == false);
    
    obj.operate();
    assert(obj.getCounter1() == 1);
    assert(obj.getCounter2() == 2);
    assert(obj.getFlag() == true);
    
    obj.operate();
    assert(obj.getCounter1() == 2);
    assert(obj.getCounter2() == 4);
    assert(obj.getFlag() == false);
    
    std::cout << "PASSED" << std::endl;
}

int main() {
    std::cout << "=== Running Basic Unit Tests ===" << std::endl << std::endl;
    
    try {
        test_basic_mutable();
        test_cache_pattern();
        test_reference_counting();
        test_const_object_modification();
        test_multiple_unconst_members();
        
        std::cout << std::endl << "✓ All basic tests PASSED" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test FAILED: " << e.what() << std::endl;
        return 1;
    }
}
