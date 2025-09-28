#include <gtest/gtest.h>
#include "vector/vector.hpp"
#include <memory>

// Custom allocator for testing
template<typename T>
class TestAllocator {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    
    template<typename U>
    struct rebind {
        using other = TestAllocator<U>;
    };
    
    TestAllocator() = default;
    
    template<typename U>
    TestAllocator(const TestAllocator<U>&) {}
    
    pointer allocate(size_type n) {
        ++allocation_count;
        total_allocated += n * sizeof(T);
        return static_cast<pointer>(::operator new(n * sizeof(T)));
    }
    
    void deallocate(pointer p, size_type n) {
        ++deallocation_count;
        total_deallocated += n * sizeof(T);
        ::operator delete(p);
    }
    
    template<typename U, typename... Args>
    void construct(U* p, Args&&... args) {
        ++construction_count;
        new (p) U(std::forward<Args>(args)...);
    }
    
    template<typename U>
    void destroy(U* p) {
        ++destruction_count;
        p->~U();
    }
    
    // Static counters for testing
    static size_type allocation_count;
    static size_type deallocation_count;
    static size_type construction_count;
    static size_type destruction_count;
    static size_type total_allocated;
    static size_type total_deallocated;
    
    static void reset_counters() {
        allocation_count = 0;
        deallocation_count = 0;
        construction_count = 0;
        destruction_count = 0;
        total_allocated = 0;
        total_deallocated = 0;
    }
};

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::allocation_count = 0;

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::deallocation_count = 0;

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::construction_count = 0;

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::destruction_count = 0;

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::total_allocated = 0;

template<typename T>
typename TestAllocator<T>::size_type TestAllocator<T>::total_deallocated = 0;

class AllocatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        TestAllocator<int>::reset_counters();
    }
    
    void TearDown() override {
        TestAllocator<int>::reset_counters();
    }
};

TEST_F(AllocatorTest, CustomAllocatorUsage) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    {
        TestVector v;
        EXPECT_EQ(TestAllocator<int>::allocation_count, 0);
        
        v.push_back(1);
        EXPECT_GE(TestAllocator<int>::allocation_count, 1);
        EXPECT_GE(TestAllocator<int>::construction_count, 1);
        
        v.push_back(2);
        v.push_back(3);
    }
    
    // Allocations should be balanced with deallocations
    EXPECT_EQ(TestAllocator<int>::allocation_count, TestAllocator<int>::deallocation_count);
    EXPECT_EQ(TestAllocator<int>::construction_count, TestAllocator<int>::destruction_count);
}

TEST_F(AllocatorTest, ReserveWithCustomAllocator) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    TestVector v;
    
    v.reserve(10);
    EXPECT_EQ(TestAllocator<int>::allocation_count, 1);
    EXPECT_EQ(TestAllocator<int>::total_allocated, 10 * sizeof(int));
    
    // Adding elements should not cause reallocation
    size_t old_allocation_count = TestAllocator<int>::allocation_count;
    for (int i = 0; i < 5; ++i) {
        v.push_back(i);
    }
    EXPECT_EQ(TestAllocator<int>::allocation_count, old_allocation_count);
}

TEST_F(AllocatorTest, CopyWithCustomAllocator) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    TestAllocator<int>::reset_counters();
    
    TestVector original(3, 42);
    TestVector copy(original);
    
    EXPECT_GE(TestAllocator<int>::allocation_count, 2); // Original + copy
    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(copy[0], 42);
    EXPECT_EQ(copy[1], 42);
    EXPECT_EQ(copy[2], 42);
}

TEST_F(AllocatorTest, MoveWithCustomAllocator) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    TestAllocator<int>::reset_counters();
    
    TestVector original(3, 42);
    size_t original_allocation_count = TestAllocator<int>::allocation_count;
    
    TestVector moved(std::move(original));
    
    // Move should not cause new allocation
    EXPECT_EQ(TestAllocator<int>::allocation_count, original_allocation_count);
    EXPECT_EQ(moved.size(), 3);
    EXPECT_TRUE(original.empty());
}

TEST_F(AllocatorTest, ResizeWithCustomAllocator) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    TestVector v = {1, 2, 3};
    TestAllocator<int>::reset_counters();
    
    v.resize(5);
    EXPECT_GE(TestAllocator<int>::construction_count, 2); // Two new elements constructed
    
    v.resize(2);
    EXPECT_GE(TestAllocator<int>::destruction_count, 3); // Three elements destroyed
}

// Test allocator that throws on allocation
class ThrowingAllocator {
public:
    using value_type = int;
    using pointer = int*;
    
    template<typename U>
    struct rebind {
        using other = ThrowingAllocator;
    };
    
    pointer allocate(std::size_t n) {
        throw std::bad_alloc();
    }
    
    void deallocate(pointer p, std::size_t n) {
        ::operator delete(p);
    }
};

TEST_F(AllocatorTest, ExceptionSafety) {
    using ThrowingVector = my::vector<int, ThrowingAllocator>;
    
    ThrowingVector v;
    
    // This should throw bad_alloc
    EXPECT_THROW(v.reserve(100), std::bad_alloc);
    
    // Vector should remain in valid state
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.size(), 0);
}

TEST_F(AllocatorTest, AllocatorPropagation) {
    using TestVector = my::vector<int, TestAllocator<int>>;
    
    TestAllocator<int> alloc;
    TestVector v(alloc);
    
    // get_allocator should return a copy of our allocator
    auto v_alloc = v.get_allocator();
    
    // Test that allocator is properly propagated in copy/move
    TestVector v2 = v;
    TestVector v3 = std::move(v);
}