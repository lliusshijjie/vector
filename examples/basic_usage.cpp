#include <iostream>
#include "vector/vector.hpp"

int main() {
    std::cout << "=== Basic Vector Usage Examples ===\n\n";
    
    // 1. Default construction
    std::cout << "1. Default construction:\n";
    my::vector<int> v1;
    std::cout << "   Size: " << v1.size() << ", Capacity: " << v1.capacity() << "\n\n";
    
    // 2. Size construction
    std::cout << "2. Size construction:\n";
    my::vector<int> v2(5);
    std::cout << "   Size: " << v2.size() << ", Elements: ";
    for (int i = 0; i < v2.size(); ++i) {
        std::cout << v2[i] << " ";
    }
    std::cout << "\n\n";
    
    // 3. Size and value construction
    std::cout << "3. Size and value construction:\n";
    my::vector<int> v3(3, 42);
    std::cout << "   Size: " << v3.size() << ", Elements: ";
    for (int value : v3) {
        std::cout << value << " ";
    }
    std::cout << "\n\n";
    
    // 4. Initializer list construction
    std::cout << "4. Initializer list construction:\n";
    my::vector<int> v4 = {1, 2, 3, 4, 5};
    std::cout << "   Size: " << v4.size() << ", Elements: ";
    for (auto it = v4.begin(); it != v4.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n\n";
    
    // 5. Push back
    std::cout << "5. Push back operations:\n";
    my::vector<int> v5;
    for (int i = 0; i < 5; ++i) {
        v5.push_back(i * 10);
    }
    std::cout << "   Size: " << v5.size() << ", Elements: ";
    for (int value : v5) {
        std::cout << value << " ";
    }
    std::cout << "\n\n";
    
    // 6. Emplace back
    std::cout << "6. Emplace back operations:\n";
    my::vector<std::pair<int, std::string>> v6;
    v6.emplace_back(1, "one");
    v6.emplace_back(2, "two");
    v6.emplace_back(3, "three");
    
    std::cout << "   Size: " << v6.size() << "\n";
    for (const auto& p : v6) {
        std::cout << "   (" << p.first << ", " << p.second << ") ";
    }
    std::cout << "\n\n";
    
    // 7. Insert operations
    std::cout << "7. Insert operations:\n";
    my::vector<int> v7 = {10, 20, 30};
    v7.insert(v7.begin() + 1, 15);
    v7.insert(v7.end(), 40);
    
    std::cout << "   Size: " << v7.size() << ", Elements: ";
    for (int value : v7) {
        std::cout << value << " ";
    }
    std::cout << "\n\n";
    
    // 8. Erase operations
    std::cout << "8. Erase operations:\n";
    my::vector<int> v8 = {1, 2, 3, 4, 5, 6};
    v8.erase(v8.begin() + 2); // Remove element at index 2 (value 3)
    v8.erase(v8.begin() + 1, v8.begin() + 3); // Remove elements 1-2
    
    std::cout << "   Size: " << v8.size() << ", Elements: ";
    for (int value : v8) {
        std::cout << value << " ";
    }
    std::cout << "\n\n";
    
    // 9. Reserve and capacity management
    std::cout << "9. Reserve and capacity management:\n";
    my::vector<int> v9;
    std::cout << "   Initial - Size: " << v9.size() << ", Capacity: " << v9.capacity() << "\n";
    
    v9.reserve(10);
    std::cout << "   After reserve(10) - Size: " << v9.size() << ", Capacity: " << v9.capacity() << "\n";
    
    for (int i = 0; i < 5; ++i) {
        v9.push_back(i);
    }
    std::cout << "   After adding 5 elements - Size: " << v9.size() << ", Capacity: " << v9.capacity() << "\n";
    
    v9.shrink_to_fit();
    std::cout << "   After shrink_to_fit() - Size: " << v9.size() << ", Capacity: " << v9.capacity() << "\n\n";
    
    // 10. STL algorithm compatibility
    std::cout << "10. STL algorithm compatibility:\n";
    my::vector<int> v10 = {5, 2, 8, 1, 9, 3};
    
    std::cout << "   Original: ";
    for (int value : v10) {
        std::cout << value << " ";
    }
    std::cout << "\n";
    
    std::sort(v10.begin(), v10.end());
    std::cout << "   Sorted: ";
    for (int value : v10) {
        std::cout << value << " ";
    }
    std::cout << "\n";
    
    auto found = std::find(v10.begin(), v10.end(), 5);
    if (found != v10.end()) {
        std::cout << "   Found value 5 at position: " << (found - v10.begin()) << "\n";
    }
    
    std::cout << "\n=== All examples completed successfully! ===\n";
    
    return 0;
}