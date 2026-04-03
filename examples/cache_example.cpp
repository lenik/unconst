/**
 * @file cache_example.cpp
 * @brief Example demonstrating lazy evaluation with __unconst
 * 
 * ============================================================================
 * IMPORTANT: This example demonstrates a CRITICAL optimization pattern
 * ============================================================================
 * 
 * Lazy evaluation with caching is ONE OF THE PRIMARY USE CASES for the
 * __unconst modifier. This pattern is ESSENTIAL for:
 * 
 * - Performance optimization in const methods
 * - Avoiding redundant computations
 * - Maintaining clean interfaces while optimizing implementations
 * 
 * Without __unconst, developers would have to choose between:
 * 1. Breaking const-correctness (unacceptable)
 * 2. Recomputing on every call (unacceptable performance)
 * 
 * The __unconst modifier provides a THIRD WAY that preserves both
 * correctness AND performance. This is FUNDAMENTAL to high-performance
 * C++ library design.
 * ============================================================================
 */

#include "unconst"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>

class DataProcessor {
private:
    std::string m_data;                          // Regular member variable
    
    // Cache fields - internal mutable state (STRONGLY RECOMMENDED pattern)
    __unconst std::string __cached_result;       // Cache (STRONGLY RECOMMENDED)
    __unconst bool __cache_valid;                // Cache flag (STRONGLY RECOMMENDED)
    
    std::string expensive_computation() const {
        std::cout << "  [Performing expensive computation...]" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return "Processed: " + m_data + " [RESULT]";
    }

public:
    DataProcessor(const std::string& input) 
        : m_data(input), __cached_result(""), __cache_valid(false) {}
    
    std::string getResult() const {
        if (!__cache_valid) {
            __cached_result = expensive_computation();
            __cache_valid = true;
        } else {
            std::cout << "  [Using cached result]" << std::endl;
        }
        return __cached_result;
    }
    
    void setData(const std::string& new_data) {
        m_data = new_data;
        __cache_valid = false;  // Invalidate cache
    }
};

int main() {
    std::cout << "=== Cache Example with __unconst ===" << std::endl << std::endl;
    
    const DataProcessor processor("test data");
    
    std::cout << "First call to getResult():" << std::endl;
    std::string result1 = processor.getResult();
    std::cout << "Result: " << result1 << std::endl << std::endl;
    
    std::cout << "Second call to getResult():" << std::endl;
    std::string result2 = processor.getResult();
    std::cout << "Result: " << result2 << std::endl << std::endl;
    
    std::cout << "Example completed successfully!" << std::endl;
    
    return 0;
}
