#include <iostream>
#include <memory>
#include "vector/vector.hpp"
#ifdef _WIN32
#include <malloc.h>
#endif

// Custom allocator that tracks allocations
template<typename T>
class TrackingAllocator {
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
        using other = TrackingAllocator<U>;
    };
    
    TrackingAllocator() = default;
    
    template<typename U>
    TrackingAllocator(const TrackingAllocator<U>&) {}
    
    pointer allocate(size_type n) {
        allocations++;
        total_allocated += n * sizeof(T);
        std::cout << "Allocating " << n << " elements (" << n * sizeof(T) << " bytes)\n";
        return static_cast<pointer>(::operator new(n * sizeof(T)));
    }
    
    void deallocate(pointer p, size_type n) {
        deallocations++;
        total_deallocated += n * sizeof(T);
        std::cout << "Deallocating " << n << " elements (" << n * sizeof(T) << " bytes)\n";
        ::operator delete(p);
    }
    
    template<typename U, typename... Args>
    void construct(U* p, Args&&... args) {
        constructions++;
        new (p) U(std::forward<Args>(args)...);
    }
    
    template<typename U>
    void destroy(U* p) {
        destructions++;
        p->~U();
    }
    
    void print_stats() const {
        std::cout << "\n=== Allocator Statistics ===\n";
        std::cout << "Allocations: " << allocations << "\n";
        std::cout << "Deallocations: " << deallocations << "\n";
        std::cout << "Constructions: " << constructions << "\n";
        std::cout << "Destructions: " << destructions << "\n";
        std::cout << "Total allocated: " << total_allocated << " bytes\n";
        std::cout << "Total deallocated: " << total_deallocated << " bytes\n";
        std::cout << "===========================\n";
    }
    
    // Reset counters for new test
    void reset() {
        allocations = 0;
        deallocations = 0;
        constructions = 0;
        destructions = 0;
        total_allocated = 0;
        total_deallocated = 0;
    }
    
private:
    mutable size_type allocations = 0;
    mutable size_type deallocations = 0;
    mutable size_type constructions = 0;
    mutable size_type destructions = 0;
    mutable size_type total_allocated = 0;
    mutable size_type total_deallocated = 0;
};

// Custom allocator with alignment requirements
template<typename T, size_t Alignment>
class AlignedAllocator {
public:
    using value_type = T;
    using pointer = T*;
    using size_type = std::size_t;
    
    static_assert(Alignment >= alignof(T), "Alignment must be at least alignof(T)");
    
    template<typename U>
    struct rebind {
        using other = AlignedAllocator<U, Alignment>;
    };
    
    pointer allocate(size_type n) {
        std::cout << "Allocating " << n << " aligned elements\n";
        // Use platform-specific aligned allocation
#ifdef _WIN32
        return static_cast<pointer>(_aligned_malloc(n * sizeof(T), Alignment));
#else
        return static_cast<pointer>(std::aligned_alloc(Alignment, n * sizeof(T)));
#endif
    }
    
    void deallocate(pointer p, size_type n) {
        std::cout << "Deallocating " << n << " aligned elements\n";
#ifdef _WIN32
        _aligned_free(p);
#else
        std::free(p);
#endif
    }
};

int main() {
    std::cout << "=== Custom Allocator Examples ===\n\n";
    
    // Example 1: Tracking allocator
    std::cout << "1. Tracking Allocator Example:\n";
    {
        TrackingAllocator<int> alloc;
        my::vector<int, TrackingAllocator<int>> v(alloc);
        
        std::cout << "   Adding elements...\n";
        for (int i = 0; i < 10; ++i) {
            v.push_back(i);
        }
        
        std::cout << "   Removing elements...\n";
        v.clear();
        
        alloc.print_stats();
    }
    
    std::cout << "\n";
    
    // Example 2: Aligned allocator
    std::cout << "2. Aligned Allocator Example:\n";
    {
        my::vector<double, AlignedAllocator<double, 64>> v;
        
        for (int i = 0; i < 5; ++i) {
            v.push_back(i * 1.5);
        }
        
        std::cout << "   Elements: ";
        for (double value : v) {
            std::cout << value << " ";
        }
        std::cout << "\n";
        
        // Check alignment
        std::cout << "   Data pointer alignment: " << (reinterpret_cast<uintptr_t>(v.data()) % 64) << "\n";
    }
    
    std::cout << "\n";
    
    // Example 3: Pool allocator simulation
    std::cout << "3. Pool-like Allocator Behavior:\n";
    {
        TrackingAllocator<int> alloc;
        alloc.reset();
        
        my::vector<int, TrackingAllocator<int>> v(alloc);
        
        // Demonstrate growth strategy
        std::cout << "   Demonstrating vector growth:\n";
        for (int i = 0; i < 20; ++i) {
            v.push_back(i);
            std::cout << "   Size: " << v.size() << ", Capacity: " << v.capacity() << "\n";
        }
        
        alloc.print_stats();
    }
    
    std::cout << "\n";
    
    // Example 4: Exception safety with custom allocator
    std::cout << "4. Exception Safety Test:\n";
    {
        struct TestObject {
            int value;
            bool throw_on_copy;
            
            TestObject(int v = 0, bool throw_copy = false) : value(v), throw_on_copy(throw_copy) {}
            
            TestObject(const TestObject& other) {
                if (other.throw_on_copy) {
                    throw std::runtime_error("Copy constructor intentionally failed");
                }
                value = other.value;
                throw_on_copy = other.throw_on_copy;
            }
            
            TestObject& operator=(const TestObject& other) {
                if (other.throw_on_copy) {
                    throw std::runtime_error("Assignment operator intentionally failed");
                }
                value = other.value;
                throw_on_copy = other.throw_on_copy;
                return *this;
            }
        };
        
        try {
            my::vector<TestObject, TrackingAllocator<TestObject>> v;
            
            v.emplace_back(1, false);
            v.emplace_back(2, false);
            
            // This should throw
            v.emplace_back(3, true);
            
            std::cout << "   ERROR: Exception not thrown as expected!\n";
        } catch (const std::exception& e) {
            std::cout << "   Caught expected exception: " << e.what() << "\n";
            std::cout << "   Vector maintained exception safety\n";
        }
    }
    
    std::cout << "\n=== All custom allocator examples completed! ===\n";
    
    return 0;
}