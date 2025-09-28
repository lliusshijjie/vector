#include <gtest/gtest.h>
#include "vector/vector.hpp"
#include <vector>
#include <algorithm>

class VectorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
    
    void TearDown() override {
        // Cleanup code if needed
    }
};

TEST_F(VectorTest, DefaultConstructor) {
    my::vector<int> v;
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.size(), 0);
    EXPECT_EQ(v.capacity(), 0);
}

TEST_F(VectorTest, SizeConstructor) {
    my::vector<int> v(5);
    EXPECT_FALSE(v.empty());
    EXPECT_EQ(v.size(), 5);
    EXPECT_GE(v.capacity(), 5);
    
    for (size_t i = 0; i < v.size(); ++i) {
        EXPECT_EQ(v[i], 0);
    }
}

TEST_F(VectorTest, SizeValueConstructor) {
    my::vector<int> v(3, 42);
    EXPECT_EQ(v.size(), 3);
    
    for (size_t i = 0; i < v.size(); ++i) {
        EXPECT_EQ(v[i], 42);
    }
}

TEST_F(VectorTest, CopyConstructor) {
    my::vector<int> original(3, 10);
    my::vector<int> copy(original);
    
    EXPECT_EQ(original.size(), copy.size());
    for (size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(original[i], copy[i]);
    }
}

TEST_F(VectorTest, MoveConstructor) {
    my::vector<int> original(3, 10);
    my::vector<int> moved(std::move(original));
    
    EXPECT_EQ(moved.size(), 3);
    EXPECT_TRUE(original.empty());
    
    for (size_t i = 0; i < moved.size(); ++i) {
        EXPECT_EQ(moved[i], 10);
    }
}

TEST_F(VectorTest, InitializerListConstructor) {
    my::vector<int> v = {1, 2, 3, 4, 5};
    EXPECT_EQ(v.size(), 5);
    
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(v[i], i + 1);
    }
}

TEST_F(VectorTest, AssignmentOperator) {
    my::vector<int> v1(3, 10);
    my::vector<int> v2(2, 20);
    
    v2 = v1;
    EXPECT_EQ(v1.size(), v2.size());
    
    for (size_t i = 0; i < v1.size(); ++i) {
        EXPECT_EQ(v1[i], v2[i]);
    }
}

TEST_F(VectorTest, MoveAssignmentOperator) {
    my::vector<int> v1(3, 10);
    my::vector<int> v2;
    
    v2 = std::move(v1);
    EXPECT_EQ(v2.size(), 3);
    EXPECT_TRUE(v1.empty());
    
    for (size_t i = 0; i < v2.size(); ++i) {
        EXPECT_EQ(v2[i], 10);
    }
}

TEST_F(VectorTest, ElementAccess) {
    my::vector<int> v = {1, 2, 3};
    
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
    
    EXPECT_EQ(v.at(0), 1);
    EXPECT_EQ(v.at(1), 2);
    EXPECT_EQ(v.at(2), 3);
    
    EXPECT_THROW(v.at(3), std::out_of_range);
    
    EXPECT_EQ(v.front(), 1);
    EXPECT_EQ(v.back(), 3);
}

TEST_F(VectorTest, PushBack) {
    my::vector<int> v;
    
    v.push_back(1);
    EXPECT_EQ(v.size(), 1);
    EXPECT_EQ(v[0], 1);
    
    v.push_back(2);
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v[1], 2);
}

TEST_F(VectorTest, EmplaceBack) {
    my::vector<std::pair<int, int>> v;
    
    v.emplace_back(1, 2);
    EXPECT_EQ(v.size(), 1);
    EXPECT_EQ(v[0].first, 1);
    EXPECT_EQ(v[0].second, 2);
}

TEST_F(VectorTest, PopBack) {
    my::vector<int> v = {1, 2, 3};
    
    v.pop_back();
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v.back(), 2);
    
    v.pop_back();
    EXPECT_EQ(v.size(), 1);
    EXPECT_EQ(v.back(), 1);
}

TEST_F(VectorTest, Clear) {
    my::vector<int> v(5, 10);
    
    v.clear();
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.size(), 0);
}

TEST_F(VectorTest, Reserve) {
    my::vector<int> v;
    
    v.reserve(10);
    EXPECT_GE(v.capacity(), 10);
    EXPECT_TRUE(v.empty());
    
    // Adding elements should not require reallocation
    size_t old_capacity = v.capacity();
    for (int i = 0; i < 5; ++i) {
        v.push_back(i);
    }
    EXPECT_EQ(v.capacity(), old_capacity);
}

TEST_F(VectorTest, Resize) {
    my::vector<int> v = {1, 2, 3};
    
    v.resize(5);
    EXPECT_EQ(v.size(), 5);
    EXPECT_EQ(v[3], 0);
    EXPECT_EQ(v[4], 0);
    
    v.resize(2);
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
}

TEST_F(VectorTest, Iterators) {
    my::vector<int> v = {1, 2, 3, 4, 5};
    
    // Forward iteration
    int expected = 1;
    for (auto it = v.begin(); it != v.end(); ++it) {
        EXPECT_EQ(*it, expected++);
    }
    
    // Reverse iteration
    expected = 5;
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        EXPECT_EQ(*it, expected--);
    }
    
    // Range-based for loop
    expected = 1;
    for (int value : v) {
        EXPECT_EQ(value, expected++);
    }
}

TEST_F(VectorTest, Swap) {
    my::vector<int> v1 = {1, 2, 3};
    my::vector<int> v2 = {4, 5};
    
    v1.swap(v2);
    
    EXPECT_EQ(v1.size(), 2);
    EXPECT_EQ(v2.size(), 3);
    
    EXPECT_EQ(v1[0], 4);
    EXPECT_EQ(v1[1], 5);
    EXPECT_EQ(v2[0], 1);
    EXPECT_EQ(v2[1], 2);
    EXPECT_EQ(v2[2], 3);
}

TEST_F(VectorTest, Insert) {
    my::vector<int> v = {1, 2, 3};
    
    auto it = v.insert(v.begin() + 1, 99);
    EXPECT_EQ(v.size(), 4);
    EXPECT_EQ(*it, 99);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 99);
    EXPECT_EQ(v[2], 2);
    EXPECT_EQ(v[3], 3);
}

TEST_F(VectorTest, Erase) {
    my::vector<int> v = {1, 2, 3, 4, 5};
    
    auto it = v.erase(v.begin() + 1);
    EXPECT_EQ(v.size(), 4);
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 3);
    EXPECT_EQ(v[2], 4);
    EXPECT_EQ(v[3], 5);
}

TEST_F(VectorTest, ComparisonOperators) {
    my::vector<int> v1 = {1, 2, 3};
    my::vector<int> v2 = {1, 2, 3};
    my::vector<int> v3 = {1, 2, 4};
    
    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 == v3);
    EXPECT_TRUE(v1 != v3);
    EXPECT_TRUE(v1 < v3);
    EXPECT_TRUE(v3 > v1);
    EXPECT_TRUE(v1 <= v2);
    EXPECT_TRUE(v1 >= v2);
}

TEST_F(VectorTest, STLCompatibility) {
    my::vector<int> v = {3, 1, 4, 1, 5};
    
    // Test with STL algorithms
    std::sort(v.begin(), v.end());
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
    
    auto found = std::find(v.begin(), v.end(), 4);
    EXPECT_NE(found, v.end());
    EXPECT_EQ(*found, 4);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}