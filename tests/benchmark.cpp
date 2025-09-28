#include "vector/vector.hpp"
#include <vector>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <random>

class Benchmark {
private:
    std::mt19937 rng;
    
public:
    Benchmark() : rng(std::random_device{}()) {}
    
    template<typename Func>
    auto measure(Func&& func, int iterations = 1) {
        auto total = std::chrono::nanoseconds(0);
        
        for (int i = 0; i < iterations; ++i) {
            auto start = std::chrono::high_resolution_clock::now();
            func();
            auto end = std::chrono::high_resolution_clock::now();
            total += (end - start);
        }
        
        return total / iterations;
    }
    
    std::vector<int> generate_data(size_t size) {
        std::vector<int> data(size);
        std::uniform_int_distribution<int> dist(1, 1000);
        for (size_t i = 0; i < size; ++i) {
            data[i] = dist(rng);
        }
        return data;
    }
    
    void run_benchmarks() {
        const size_t sizes[] = {1000, 10000, 100000, 1000000};
        
        std::cout << "=== C++ Vector Implementation Benchmark ===\n\n";
        
        for (size_t size : sizes) {
            std::cout << "Size: " << size << " elements\n";
            std::cout << std::string(60, '-') << "\n";
            
            auto data = generate_data(size);
            
            // Push back benchmark
            auto my_pushback_time = measure([&]() {
                my::vector<int> v;
                for (int value : data) {
                    v.push_back(value);
                }
            });
            
            auto std_pushback_time = measure([&]() {
                std::vector<int> v;
                for (int value : data) {
                    v.push_back(value);
                }
            });
            
            std::cout << "Push Back:" << std::setw(25) << " "
                      << std::setw(10) << my_pushback_time.count() << " ns"
                      << std::setw(10) << std_pushback_time.count() << " ns"
                      << std::setw(10) << std::fixed << std::setprecision(1) 
                      << (double)my_pushback_time.count() / std_pushback_time.count() << "x\n";
            
            // Reserve + push back benchmark
            auto my_reserve_time = measure([&]() {
                my::vector<int> v;
                v.reserve(data.size());
                for (int value : data) {
                    v.push_back(value);
                }
            });
            
            auto std_reserve_time = measure([&]() {
                std::vector<int> v;
                v.reserve(data.size());
                for (int value : data) {
                    v.push_back(value);
                }
            });
            
            std::cout << "Reserve + Push Back:" << std::setw(17) << " "
                      << std::setw(10) << my_reserve_time.count() << " ns"
                      << std::setw(10) << std_reserve_time.count() << " ns"
                      << std::setw(10) << std::fixed << std::setprecision(1)
                      << (double)my_reserve_time.count() / std_reserve_time.count() << "x\n";
            
            // Copy benchmark
            my::vector<int> my_source(data.begin(), data.end());
            std::vector<int> std_source(data.begin(), data.end());
            
            auto my_copy_time = measure([&]() {
                my::vector<int> copy = my_source;
            });
            
            auto std_copy_time = measure([&]() {
                std::vector<int> copy = std_source;
            });
            
            std::cout << "Copy:" << std::setw(30) << " "
                      << std::setw(10) << my_copy_time.count() << " ns"
                      << std::setw(10) << std_copy_time.count() << " ns"
                      << std::setw(10) << std::fixed << std::setprecision(1)
                      << (double)my_copy_time.count() / std_copy_time.count() << "x\n";
            
            // Iteration benchmark
            my::vector<int> my_vec(data.begin(), data.end());
            std::vector<int> std_vec(data.begin(), data.end());
            
            auto my_iter_time = measure([&]() {
                int sum = 0;
                for (int value : my_vec) {
                    sum += value;
                }
            });
            
            auto std_iter_time = measure([&]() {
                int sum = 0;
                for (int value : std_vec) {
                    sum += value;
                }
            });
            
            std::cout << "Iteration:" << std::setw(26) << " "
                      << std::setw(10) << my_iter_time.count() << " ns"
                      << std::setw(10) << std_iter_time.count() << " ns"
                      << std::setw(10) << std::fixed << std::setprecision(1)
                      << (double)my_iter_time.count() / std_iter_time.count() << "x\n";
            
            // Sort benchmark
            auto my_sort_time = measure([&]() {
                my::vector<int> vec(data.begin(), data.end());
                std::sort(vec.begin(), vec.end());
            });
            
            auto std_sort_time = measure([&]() {
                std::vector<int> vec(data.begin(), data.end());
                std::sort(vec.begin(), vec.end());
            });
            
            std::cout << "Sort:" << std::setw(30) << " "
                      << std::setw(10) << my_sort_time.count() << " ns"
                      << std::setw(10) << std_sort_time.count() << " ns"
                      << std::setw(10) << std::fixed << std::setprecision(1)
                      << (double)my_sort_time.count() / std_sort_time.count() << "x\n";
            
            std::cout << "\n";
        }
        
        std::cout << "Legend: my::vector | std::vector | Ratio\n";
        std::cout << "Note: Lower ratio is better (closer to 1.0x)\n";
    }
    
    void run_memory_benchmark() {
        std::cout << "\n=== Memory Usage Benchmark ===\n\n";
        
        const size_t test_size = 10000;
        
        my::vector<int> my_vec;
        std::vector<int> std_vec;
        
        size_t my_reallocations = 0;
        size_t std_reallocations = 0;
        
        size_t my_last_capacity = 0;
        size_t std_last_capacity = 0;
        
        size_t my_total_allocated = 0;
        size_t std_total_allocated = 0;
        
        for (int i = 0; i < test_size; ++i) {
            my_vec.push_back(i);
            std_vec.push_back(i);
            
            if (my_vec.capacity() > my_last_capacity) {
                my_reallocations++;
                my_total_allocated += my_vec.capacity() * sizeof(int);
                my_last_capacity = my_vec.capacity();
            }
            
            if (std_vec.capacity() > std_last_capacity) {
                std_reallocations++;
                std_total_allocated += std_vec.capacity() * sizeof(int);
                std_last_capacity = std_vec.capacity();
            }
        }
        
        std::cout << "Reallocations: " << my_reallocations << " (my::vector) vs " 
                  << std_reallocations << " (std::vector)\n";
        
        std::cout << "Total Memory Allocated: " << my_total_allocated << " bytes (my::vector) vs " 
                  << std_total_allocated << " bytes (std::vector)\n";
        
        std::cout << "Final Capacity: " << my_vec.capacity() << " (my::vector) vs " 
                  << std_vec.capacity() << " (std::vector)\n";
        
        std::cout << "Memory Efficiency: " << std::fixed << std::setprecision(1)
                  << (double)my_total_allocated / std_total_allocated << "x\n";
    }
};

int main() {
    Benchmark benchmark;
    
    std::cout << std::left << std::setw(25) << "Operation" 
              << std::setw(15) << "my::vector" 
              << std::setw(15) << "std::vector" 
              << std::setw(10) << "Ratio" << "\n";
    
    benchmark.run_benchmarks();
    benchmark.run_memory_benchmark();
    
    return 0;
}