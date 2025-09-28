#pragma once

#include <memory>
#include <stdexcept>
#include <iterator>
#include <algorithm>
#include <utility>
#include <cstring>  // For std::memmove
#include <type_traits>  // For std::is_trivially_copyable_v

namespace my {

// Forward declarations
template<typename T, typename Allocator = std::allocator<T>>
class vector;

template<typename T, typename Allocator>
class vector_iterator;

template<typename T, typename Allocator>
class vector_const_iterator;

// Iterator implementation
template<typename T, typename Allocator>
class vector_iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;
    
    vector_iterator() noexcept : ptr_(nullptr) {}
    explicit vector_iterator(pointer ptr) noexcept : ptr_(ptr) {}
    
    reference operator*() const noexcept { return *ptr_; }
    pointer operator->() const noexcept { return ptr_; }
    
    vector_iterator& operator++() noexcept { ++ptr_; return *this; }
    vector_iterator operator++(int) noexcept { auto tmp = *this; ++ptr_; return tmp; }
    
    vector_iterator& operator--() noexcept { --ptr_; return *this; }
    vector_iterator operator--(int) noexcept { auto tmp = *this; --ptr_; return tmp; }
    
    vector_iterator& operator+=(difference_type n) noexcept { ptr_ += n; return *this; }
    vector_iterator& operator-=(difference_type n) noexcept { ptr_ -= n; return *this; }
    
    vector_iterator operator+(difference_type n) const noexcept { return vector_iterator(ptr_ + n); }
    vector_iterator operator-(difference_type n) const noexcept { return vector_iterator(ptr_ - n); }
    
    difference_type operator-(const vector_iterator& other) const noexcept { return ptr_ - other.ptr_; }
    
    reference operator[](difference_type n) const noexcept { return ptr_[n]; }
    
    bool operator==(const vector_iterator& other) const noexcept { return ptr_ == other.ptr_; }
    bool operator!=(const vector_iterator& other) const noexcept { return ptr_ != other.ptr_; }
    bool operator<(const vector_iterator& other) const noexcept { return ptr_ < other.ptr_; }
    bool operator>(const vector_iterator& other) const noexcept { return ptr_ > other.ptr_; }
    bool operator<=(const vector_iterator& other) const noexcept { return ptr_ <= other.ptr_; }
    bool operator>=(const vector_iterator& other) const noexcept { return ptr_ >= other.ptr_; }
    
private:
    pointer ptr_;
    friend class vector_const_iterator<T, Allocator>;
};

template<typename T, typename Allocator>
class vector_const_iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = const T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;
    
    vector_const_iterator() noexcept : ptr_(nullptr) {}
    explicit vector_const_iterator(pointer ptr) noexcept : ptr_(ptr) {}
    vector_const_iterator(const vector_iterator<T, Allocator>& it) noexcept : ptr_(it.ptr_) {}
    
    reference operator*() const noexcept { return *ptr_; }
    pointer operator->() const noexcept { return ptr_; }
    
    vector_const_iterator& operator++() noexcept { ++ptr_; return *this; }
    vector_const_iterator operator++(int) noexcept { auto tmp = *this; ++ptr_; return tmp; }
    
    vector_const_iterator& operator--() noexcept { --ptr_; return *this; }
    vector_const_iterator operator--(int) noexcept { auto tmp = *this; --ptr_; return tmp; }
    
    vector_const_iterator& operator+=(difference_type n) noexcept { ptr_ += n; return *this; }
    vector_const_iterator& operator-=(difference_type n) noexcept { ptr_ -= n; return *this; }
    
    vector_const_iterator operator+(difference_type n) const noexcept { return vector_const_iterator(ptr_ + n); }
    vector_const_iterator operator-(difference_type n) const noexcept { return vector_const_iterator(ptr_ - n); }
    
    difference_type operator-(const vector_const_iterator& other) const noexcept { return ptr_ - other.ptr_; }
    
    reference operator[](difference_type n) const noexcept { return ptr_[n]; }
    
    bool operator==(const vector_const_iterator& other) const noexcept { return ptr_ == other.ptr_; }
    bool operator!=(const vector_const_iterator& other) const noexcept { return ptr_ != other.ptr_; }
    bool operator<(const vector_const_iterator& other) const noexcept { return ptr_ < other.ptr_; }
    bool operator>(const vector_const_iterator& other) const noexcept { return ptr_ > other.ptr_; }
    bool operator<=(const vector_const_iterator& other) const noexcept { return ptr_ <= other.ptr_; }
    bool operator>=(const vector_const_iterator& other) const noexcept { return ptr_ >= other.ptr_; }
    
private:
    pointer ptr_;
};

// Vector implementation
template<typename T, typename Allocator>
class vector {
public:
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using pointer = typename std::allocator_traits<Allocator>::pointer;
    using const_pointer = typename std::allocator_traits<Allocator>::const_pointer;
    using iterator = vector_iterator<T, Allocator>;
    using const_iterator = vector_const_iterator<T, Allocator>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    
    // Constructors
    vector() noexcept(noexcept(Allocator())) : allocator_(), data_(nullptr), size_(0), capacity_(0) {}
    
    explicit vector(const Allocator& alloc) noexcept : allocator_(alloc), data_(nullptr), size_(0), capacity_(0) {}
    
    explicit vector(size_type count, const T& value = T(), const Allocator& alloc = Allocator()) : allocator_(alloc) {
        data_ = allocate(count);
        size_ = count;
        capacity_ = count;
        
        for (size_type i = 0; i < count; ++i) {
            construct(data_ + i, value);
        }
    }
    
    template<typename InputIt, typename = typename std::enable_if<!std::is_integral<InputIt>::value>::type>
    vector(InputIt first, InputIt last, const Allocator& alloc = Allocator()) : allocator_(alloc) {
        size_type count = std::distance(first, last);
        data_ = allocate(count);
        size_ = count;
        capacity_ = count;
        
        for (size_type i = 0; i < count; ++i, ++first) {
            construct(data_ + i, *first);
        }
    }
    
    vector(const vector& other) : allocator_(other.allocator_) {
        data_ = allocate(other.size_);
        size_ = other.size_;
        capacity_ = other.size_;
        
        // Optimized copy construction
        if constexpr (std::is_trivially_copyable_v<T>) {
            if (size_ > 0) {
                std::memcpy(data_, other.data_, size_ * sizeof(T));
            }
        } else {
            for (size_type i = 0; i < size_; ++i) {
                construct(data_ + i, other.data_[i]);
            }
        }
    }
    
    vector(vector&& other) noexcept 
        : allocator_(std::move(other.allocator_))
        , data_(std::exchange(other.data_, nullptr))
        , size_(std::exchange(other.size_, 0))
        , capacity_(std::exchange(other.capacity_, 0)) {
    }
    
    vector(std::initializer_list<T> init, const Allocator& alloc = Allocator()) : allocator_(alloc) {
        data_ = allocate(init.size());
        size_ = init.size();
        capacity_ = init.size();
        
        auto it = init.begin();
        for (size_type i = 0; i < size_; ++i, ++it) {
            construct(data_ + i, *it);
        }
    }
    
    // Destructor
    ~vector() {
        clear();
        deallocate(data_, capacity_);
    }
    
    // Assignment operators
    vector& operator=(const vector& other) {
        if (this != &other) {
            vector temp(other);
            swap(temp);
        }
        return *this;
    }
    
    vector& operator=(vector&& other) noexcept {
        if (this != &other) {
            clear();
            deallocate(data_, capacity_);
            
            data_ = std::exchange(other.data_, nullptr);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
            allocator_ = std::move(other.allocator_);
        }
        return *this;
    }
    
    vector& operator=(std::initializer_list<T> init) {
        vector temp(init, allocator_);
        swap(temp);
        return *this;
    }
    
    // Element access
    reference operator[](size_type pos) { return data_[pos]; }
    const_reference operator[](size_type pos) const { return data_[pos]; }
    
    reference at(size_type pos) {
        if (pos >= size_) {
            throw std::out_of_range("vector::at");
        }
        return data_[pos];
    }
    
    const_reference at(size_type pos) const {
        if (pos >= size_) {
            throw std::out_of_range("vector::at");
        }
        return data_[pos];
    }
    
    reference front() { return data_[0]; }
    const_reference front() const { return data_[0]; }
    
    reference back() { return data_[size_ - 1]; }
    const_reference back() const { return data_[size_ - 1]; }
    
    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }
    
    // Iterators
    iterator begin() noexcept { return iterator(data_); }
    const_iterator begin() const noexcept { return const_iterator(data_); }
    const_iterator cbegin() const noexcept { return const_iterator(data_); }
    
    iterator end() noexcept { return iterator(data_ + size_); }
    const_iterator end() const noexcept { return const_iterator(data_ + size_); }
    const_iterator cend() const noexcept { return const_iterator(data_ + size_); }
    
    reverse_iterator rbegin() noexcept { return reverse_iterator(end()); }
    const_reverse_iterator rbegin() const noexcept { return const_reverse_iterator(end()); }
    const_reverse_iterator crbegin() const noexcept { return const_reverse_iterator(cend()); }
    
    reverse_iterator rend() noexcept { return reverse_iterator(begin()); }
    const_reverse_iterator rend() const noexcept { return const_reverse_iterator(begin()); }
    const_reverse_iterator crend() const noexcept { return const_reverse_iterator(cbegin()); }
    
    // Capacity
    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    size_type max_size() const noexcept { return allocator_.max_size(); }
    size_type capacity() const noexcept { return capacity_; }
    
    void reserve(size_type new_cap) {
        if (new_cap > capacity_) {
            reallocate(new_cap);
        }
    }
    
    void shrink_to_fit() {
        if (size_ < capacity_) {
            reallocate(size_);
        }
    }
    
    // Modifiers
    void clear() noexcept {
        for (size_type i = 0; i < size_; ++i) {
            destroy(data_ + i);
        }
        size_ = 0;
    }
    
    iterator insert(const_iterator pos, const T& value) {
        return insert(pos, 1, value);
    }
    
    iterator insert(const_iterator pos, size_type count, const T& value) {
        size_type index = pos - cbegin();
        
        if (size_ + count > capacity_) {
            reserve(std::max(capacity_ * 2, size_ + count));
        }
        
        // Move elements to make space - optimized for performance
        if (size_ > index) {
            // Use memmove for trivially copyable types
            if constexpr (std::is_trivially_copyable_v<T>) {
                std::memmove(data_ + index + count, data_ + index, (size_ - index) * sizeof(T));
            } else {
                // Move elements backwards one by one
                for (size_type i = size_; i > index; --i) {
                    construct(data_ + i + count - 1, std::move(data_[i - 1]));
                    destroy(data_ + i - 1);
                }
            }
        }
        
        // Insert new elements
        for (size_type i = 0; i < count; ++i) {
            construct(data_ + index + i, value);
        }
        
        size_ += count;
        return iterator(data_ + index);
    }
    
    template<typename InputIt, typename = typename std::enable_if<!std::is_integral<InputIt>::value>::type>
    iterator insert(const_iterator pos, InputIt first, InputIt last) {
        size_type count = std::distance(first, last);
        size_type index = pos - cbegin();
        
        if (size_ + count > capacity_) {
            reserve(std::max(capacity_ * 2, size_ + count));
        }
        
        // Move elements to make space - optimized for performance
        if (size_ > index) {
            // Use memmove for trivially copyable types
            if constexpr (std::is_trivially_copyable_v<T>) {
                std::memmove(data_ + index + count, data_ + index, (size_ - index) * sizeof(T));
            } else {
                // Move elements backwards one by one
                for (size_type i = size_; i > index; --i) {
                    construct(data_ + i + count - 1, std::move(data_[i - 1]));
                    destroy(data_ + i - 1);
                }
            }
        }
        
        // Insert new elements
        for (size_type i = 0; i < count; ++i, ++first) {
            construct(data_ + index + i, *first);
        }
        
        size_ += count;
        return iterator(data_ + index);
    }
    
    iterator erase(const_iterator pos) {
        return erase(pos, pos + 1);
    }
    
    iterator erase(const_iterator first, const_iterator last) {
        size_type start = first - cbegin();
        size_type count = last - first;
        
        // Destroy elements in range
        for (size_type i = start; i < start + count; ++i) {
            destroy(data_ + i);
        }
        
        // Move elements to fill gap
        for (size_type i = start + count; i < size_; ++i) {
            construct(data_ + i - count, std::move(data_[i]));
            destroy(data_ + i);
        }
        
        size_ -= count;
        return iterator(data_ + start);
    }
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            // Use safe growth strategy: 1.5x growth with overflow protection
            size_type new_capacity;
            if (capacity_ == 0) {
                new_capacity = 1;
            } else {
                // Calculate new capacity with overflow protection
                if (capacity_ > max_size() / 2) {
                    new_capacity = max_size();
                } else {
                    // Ensure minimum growth of at least 1
                    new_capacity = capacity_ + (capacity_ / 2 > 0 ? capacity_ / 2 : 1);
                    // Ensure we don't exceed max_size
                    if (new_capacity > max_size()) {
                        new_capacity = max_size();
                    }
                }
            }
            reserve(new_capacity);
        }
        construct(data_ + size_, value);
        ++size_;
    }
    
    void push_back(T&& value) {
        if (size_ >= capacity_) {
            // Use safe growth strategy: 1.5x growth with overflow protection
            size_type new_capacity;
            if (capacity_ == 0) {
                new_capacity = 1;
            } else {
                // Calculate new capacity with overflow protection
                if (capacity_ > max_size() / 2) {
                    new_capacity = max_size();
                } else {
                    // Ensure minimum growth of at least 1
                    new_capacity = capacity_ + (capacity_ / 2 > 0 ? capacity_ / 2 : 1);
                    // Ensure we don't exceed max_size
                    if (new_capacity > max_size()) {
                        new_capacity = max_size();
                    }
                }
            }
            reserve(new_capacity);
        }
        construct(data_ + size_, std::move(value));
        ++size_;
    }
    
    template<typename... Args>
    reference emplace_back(Args&&... args) {
        if (size_ >= capacity_) {
            // Use safe growth strategy: 1.5x growth with overflow protection
            size_type new_capacity;
            if (capacity_ == 0) {
                new_capacity = 1;
            } else {
                // Calculate new capacity with overflow protection
                if (capacity_ > max_size() / 2) {
                    new_capacity = max_size();
                } else {
                    // Ensure minimum growth of at least 1
                    new_capacity = capacity_ + (capacity_ / 2 > 0 ? capacity_ / 2 : 1);
                    // Ensure we don't exceed max_size
                    if (new_capacity > max_size()) {
                        new_capacity = max_size();
                    }
                }
            }
            reserve(new_capacity);
        }
        construct(data_ + size_, std::forward<Args>(args)...);
        ++size_;
        return back();
    }
    
    void pop_back() {
        if (size_ > 0) {
            --size_;
            destroy(data_ + size_);
        }
    }
    
    void resize(size_type count) {
        resize(count, T());
    }
    
    void resize(size_type count, const T& value) {
        if (count > size_) {
            if (count > capacity_) {
                reserve(count);
            }
            for (size_type i = size_; i < count; ++i) {
                construct(data_ + i, value);
            }
        } else if (count < size_) {
            for (size_type i = count; i < size_; ++i) {
                destroy(data_ + i);
            }
        }
        size_ = count;
    }
    
    void swap(vector& other) noexcept {
        using std::swap;
        swap(data_, other.data_);
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
        swap(allocator_, other.allocator_);
    }
    
    // Allocator
    allocator_type get_allocator() const noexcept { return allocator_; }
    
private:
    Allocator allocator_;
    T* data_;
    size_type size_;
    size_type capacity_;
    
    T* allocate(size_type n) {
        return std::allocator_traits<Allocator>::allocate(allocator_, n);
    }
    
    void deallocate(T* ptr, size_type n) {
        if (ptr) {
            std::allocator_traits<Allocator>::deallocate(allocator_, ptr, n);
        }
    }
    
    template<typename... Args>
    void construct(T* ptr, Args&&... args) {
        std::allocator_traits<Allocator>::construct(allocator_, ptr, std::forward<Args>(args)...);
    }
    
    void destroy(T* ptr) {
        std::allocator_traits<Allocator>::destroy(allocator_, ptr);
    }
    
    void reallocate(size_type new_capacity) {
        T* new_data = allocate(new_capacity);
        
        // Use memmove for trivially copyable types for better performance
        if constexpr (std::is_trivially_copyable_v<T>) {
            if (size_ > 0) {
                std::memmove(new_data, data_, size_ * sizeof(T));
            }
        } else {
            for (size_type i = 0; i < size_; ++i) {
                construct(new_data + i, std::move(data_[i]));
                destroy(data_ + i);
            }
        }
        
        deallocate(data_, capacity_);
        data_ = new_data;
        capacity_ = new_capacity;
    }
};

// Non-member functions
template<typename T, typename Allocator>
bool operator==(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return lhs.size() == rhs.size() && std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template<typename T, typename Allocator>
bool operator!=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return !(lhs == rhs);
}

template<typename T, typename Allocator>
bool operator<(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template<typename T, typename Allocator>
bool operator<=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return !(rhs < lhs);
}

template<typename T, typename Allocator>
bool operator>(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return rhs < lhs;
}

template<typename T, typename Allocator>
bool operator>=(const vector<T, Allocator>& lhs, const vector<T, Allocator>& rhs) {
    return !(lhs < rhs);
}

template<typename T, typename Allocator>
void swap(vector<T, Allocator>& lhs, vector<T, Allocator>& rhs) noexcept {
    lhs.swap(rhs);
}

} // namespace my