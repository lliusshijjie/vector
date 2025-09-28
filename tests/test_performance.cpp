#include <gtest/gtest.h>
#include "vector/vector.hpp"
#include <vector>
#include <chrono>
#include <random>

class PerformanceTest : public ::testing::Test {
protected:
    static constexpr size_t LARGE_SIZE = 1000000;
    static constexpr size_t MEDIUM_SIZE = 100000;
    static constexpr size_t SMALL_SIZE = 1000;
    
    void SetUp() override {
        // Initialize random number generator
        rng.seed(std::random_device{}());
    }
    
    std::mt19937 rng;
    
    template<typename Func>
    auto measure_time(Func&& func) {
        auto start = std::chrono::high_resolution_clock::now();
        func();
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    }
    
    std::vector<int> generate_random_data(size_t size) {
        std::vector<int> data(size);
        std::uniform_int_distribution<int> dist(1, 1000);
        for (size_t i = 0; i < size; ++i) {
            data[i] = dist(rng);
        }
        return data;
    }
};

TEST_F(PerformanceTest, PushBackPerformance) {
    auto data = generate_random_data(LARGE_SIZE);
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> v;
        for (int value : data) {
            v.push_back(value);
        }
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> v;
        for (int value : data) {
            v.push_back(value);
        }
    });
    
    // My vector should be within 2x of std::vector performance
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 2);
    
    std::cout << "PushBack Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, ReservePushBackPerformance) {
    auto data = generate_random_data(LARGE_SIZE);
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> v;
        v.reserve(data.size());
        for (int value : data) {
            v.push_back(value);
        }
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> v;
        v.reserve(data.size());
        for (int value : data) {
            v.push_back(value);
        }
    });
    
    // With reserve, performance should be very close
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 1.5);
    
    std::cout << "Reserve+PushBack Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, CopyPerformance) {
    auto data = generate_random_data(MEDIUM_SIZE);
    my::vector<int> source(data.begin(), data.end());
    std::vector<int> std_source(data.begin(), data.end());
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> copy = source;
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> copy = std_source;
    });
    
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 2);
    
    std::cout << "Copy Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, MovePerformance) {
    auto data = generate_random_data(MEDIUM_SIZE);
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> source(data.begin(), data.end());
        my::vector<int> moved = std::move(source);
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> source(data.begin(), data.end());
        std::vector<int> moved = std::move(source);
    });
    
    // Move should be very fast for both
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 2);
    
    std::cout << "Move Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, IterationPerformance) {
    auto data = generate_random_data(LARGE_SIZE);
    my::vector<int> my_vec(data.begin(), data.end());
    std::vector<int> std_vec(data.begin(), data.end());
    
    int my_sum = 0;
    auto my_vector_time = measure_time([&]() {
        for (int value : my_vec) {
            my_sum += value;
        }
    });
    
    int std_sum = 0;
    auto std_vector_time = measure_time([&]() {
        for (int value : std_vec) {
            std_sum += value;
        }
    });
    
    EXPECT_EQ(my_sum, std_sum);
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 1.5);
    
    std::cout << "Iteration Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, SortPerformance) {
    auto data = generate_random_data(MEDIUM_SIZE);
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> vec(data.begin(), data.end());
        std::sort(vec.begin(), vec.end());
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> vec(data.begin(), data.end());
        std::sort(vec.begin(), vec.end());
    });
    
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 2);
    
    std::cout << "Sort Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, InsertPerformance) {
    auto data = generate_random_data(SMALL_SIZE);
    
    auto my_vector_time = measure_time([&]() {
        my::vector<int> vec;
        for (int value : data) {
            vec.insert(vec.begin(), value); // Insert at beginning (worst case)
        }
    });
    
    auto std_vector_time = measure_time([&]() {
        std::vector<int> vec;
        for (int value : data) {
            vec.insert(vec.begin(), value);
        }
    });
    
    EXPECT_LE(my_vector_time.count(), std_vector_time.count() * 3);
    
    std::cout << "Insert at Beginning Performance:\n";
    std::cout << "my::vector: " << my_vector_time.count() << " us\n";
    std::cout << "std::vector: " << std_vector_time.count() << " us\n";
}

TEST_F(PerformanceTest, MemoryUsage) {
    const size_t test_size = 1000;
    
    my::vector<int> my_vec;
    std::vector<int> std_vec;
    
    // Track memory usage by checking capacity growth
    size_t my_reallocations = 0;
    size_t std_reallocations = 0;
    
    size_t my_last_capacity = 0;
    size_t std_last_capacity = 0;
    
    for (int i = 0; i < test_size; ++i) {
        my_vec.push_back(i);
        std_vec.push_back(i);
        
        if (my_vec.capacity() > my_last_capacity) {
            my_reallocations++;
            my_last_capacity = my_vec.capacity();
        }
        
        if (std_vec.capacity() > std_last_capacity) {
            std_reallocations++;
            std_last_capacity = std_vec.capacity();
        }
    }
    
    // Both should use similar growth strategy
    EXPECT_NEAR(my_reallocations, std_reallocations, 2);
    
    std::cout << "Memory Reallocations:\n";
    std::cout << "my::vector: " << my_reallocations << " reallocations\n";
    std::cout << "std::vector: " << std_reallocations << " reallocations\n";
}