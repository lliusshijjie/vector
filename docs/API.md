# Vector API Documentation

## Overview

This is a C++ vector container implementation that aims to be compatible with the C++ Standard Library's `std::vector` while providing high performance.

## Header File

```cpp
#include "vector/vector.hpp"
```

## Namespace

All classes and functions are defined in the `my` namespace:

```cpp
namespace my {
    template<typename T, typename Allocator = std::allocator<T>>
    class vector;
    
    // Non-member functions...
}
```

## Class Template `vector`

### Template Parameters

- `T`: The type of elements stored in the vector
- `Allocator`: The allocator type (default: `std::allocator<T>`)

### Member Types

| Type | Description |
|------|-------------|
| `value_type` | `T` |
| `allocator_type` | `Allocator` |
| `size_type` | `std::size_t` |
| `difference_type` | `std::ptrdiff_t` |
| `reference` | `value_type&` |
| `const_reference` | `const value_type&` |
| `pointer` | Allocator's pointer type |
| `const_pointer` | Allocator's const pointer type |
| `iterator` | Random access iterator |
| `const_iterator` | Constant random access iterator |
| `reverse_iterator` | `std::reverse_iterator<iterator>` |
| `const_reverse_iterator` | `std::reverse_iterator<const_iterator>` |

### Constructors

```cpp
vector();
vector(const Allocator& alloc);
vector(size_type count, const T& value, const Allocator& alloc = Allocator());
vector(size_type count, const Allocator& alloc = Allocator());
template<typename InputIt>
vector(InputIt first, InputIt last, const Allocator& alloc = Allocator());
vector(const vector& other);
vector(vector&& other) noexcept;
vector(std::initializer_list<T> init, const Allocator& alloc = Allocator());
```

### Destructor

```cpp
~vector();
```

### Assignment Operators

```cpp
vector& operator=(const vector& other);
vector& operator=(vector&& other) noexcept;
vector& operator=(std::initializer_list<T> init);
```

### Element Access

```cpp
reference operator[](size_type pos);
const_reference operator[](size_type pos) const;
reference at(size_type pos);
const_reference at(size_type pos) const;
reference front();
const_reference front() const;
reference back();
const_reference back() const;
T* data() noexcept;
const T* data() const noexcept;
```

### Iterators

```cpp
iterator begin() noexcept;
const_iterator begin() const noexcept;
const_iterator cbegin() const noexcept;
iterator end() noexcept;
const_iterator end() const noexcept;
const_iterator cend() const noexcept;
reverse_iterator rbegin() noexcept;
const_reverse_iterator rbegin() const noexcept;
const_reverse_iterator crbegin() const noexcept;
reverse_iterator rend() noexcept;
const_reverse_iterator rend() const noexcept;
const_reverse_iterator crend() const noexcept;
```

### Capacity

```cpp
bool empty() const noexcept;
size_type size() const noexcept;
size_type max_size() const noexcept;
size_type capacity() const noexcept;
void reserve(size_type new_cap);
void shrink_to_fit();
```

### Modifiers

```cpp
void clear() noexcept;
iterator insert(const_iterator pos, const T& value);
iterator insert(const_iterator pos, size_type count, const T& value);
template<typename InputIt>
iterator insert(const_iterator pos, InputIt first, InputIt last);
iterator erase(const_iterator pos);
iterator erase(const_iterator first, const_iterator last);
void push_back(const T& value);
void push_back(T&& value);
template<typename... Args>
reference emplace_back(Args&&... args);
void pop_back();
void resize(size_type count);
void resize(size_type count, const T& value);
void swap(vector& other) noexcept;
```

### Allocator

```cpp
allocator_type get_allocator() const noexcept;
```

## Non-member Functions

```cpp
template<typename T, typename Allocator>
bool operator==(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
bool operator!=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
bool operator<(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
bool operator<=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
bool operator>(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
bool operator>=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs);

template<typename T, typename Allocator>
void swap(vector<T, Allocator>& lhs, vector<T, Allocator>& rhs) noexcept;
```

## Exception Safety

- **Basic guarantee**: If an exception is thrown, the vector remains in a valid state
- **Strong guarantee**: For most operations, if an exception is thrown, the vector is unchanged
- **No-throw guarantee**: Move operations and swap are noexcept

## Iterator Invalidation

| Operation | Invalidated Iterators |
|-----------|---------------------|
| `push_back`, `emplace_back` | All if reallocation occurs, otherwise only `end()` |
| `insert` | All if reallocation occurs, otherwise all from insertion point |
| `erase` | All from erase point to end |
| `reserve` | All if reallocation occurs |
| `clear` | All |
| `resize` | All if reallocation occurs |

## Performance Characteristics

- **Access**: O(1) for random access
- **Insertion/Deletion**: 
  - O(1) amortized for `push_back`/`pop_back`
  - O(n) for insertion/deletion in the middle
- **Memory**: Uses exponential growth strategy (typically 2x)

## Example Usage

```cpp
#include "vector/vector.hpp"
#include <iostream>

int main() {
    my::vector<int> v = {1, 2, 3, 4, 5};
    
    // Add elements
    v.push_back(6);
    v.emplace_back(7);
    
    // Access elements
    std::cout << "First: " << v.front() << std::endl;
    std::cout << "Last: " << v.back() << std::endl;
    
    // Iterate
    for (int value : v) {
        std::cout << value << " ";
    }
    std::cout << std::endl;
    
    // Use with STL algorithms
    std::sort(v.begin(), v.end());
    
    return 0;
}
```