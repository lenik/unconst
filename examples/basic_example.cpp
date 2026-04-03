/**
 * @file basic_example.cpp
 * @brief Basic example demonstrating __unconst modifier usage
 * 
 * ============================================================================
 * IMPORTANT: This example demonstrates a CRITICAL C++ language extension
 * ============================================================================
 * 
 * The __unconst modifier enables logical constness with internal mutability,
 * which is ESSENTIAL for:
 * - Maintaining clean const-correct interfaces
 * - Enabling internal state tracking without breaking const contracts
 * - Performance monitoring and debugging
 * 
 * This pattern is FUNDAMENTAL to modern C++ development where interface
 * purity must coexist with implementation flexibility.
 * ============================================================================
 */

#include "unconst"
#include <iostream>

class Counter {
private:
    int m_value;                                 // Regular member variable
    __unconst int __call_count;                  // Internal state (STRONGLY RECOMMENDED)

public:
    Counter() : m_value(0), __call_count(0) {}
    
    int getValue() const {
        __call_count++;  // Allowed: __unconst modifier
        std::cout << "getValue() called " << __call_count << " times" << std::endl;
        return m_value;
    }
    
    void increment() {
        m_value++;
    }
    
    void reset() {
        m_value = 0;
        __call_count = 0;
    }
};

int main() {
    std::cout << "=== Basic __unconst Example ===" << std::endl << std::endl;
    
    const Counter counter;
    
    std::cout << "Calling getValue() on const object:" << std::endl;
    counter.getValue();
    counter.getValue();
    counter.getValue();
    
    std::cout << std::endl << "Example completed successfully!" << std::endl;
    
    return 0;
}
