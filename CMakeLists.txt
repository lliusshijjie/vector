cmake_minimum_required(VERSION 3.15)
project(vector VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -O3")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /O2")
endif()

# Include directories
include_directories(include)

# Library target
add_library(vector
    src/vector.cpp
)

# Public headers
target_include_directories(vector PUBLIC include)

# Testing
option(BUILD_TESTING "Build tests" ON)
option(USE_GOOGLETEST "Use Google Test framework" ON)

if(BUILD_TESTING)
    enable_testing()
    
    if(USE_GOOGLETEST)
        # Find Google Test using vcpkg
        find_package(GTest CONFIG REQUIRED)
        
        # Google Test based tests
        add_executable(gtest_vector_tests
            tests/test_vector.cpp
        )
        target_link_libraries(gtest_vector_tests vector GTest::gtest GTest::gtest_main)
        add_test(NAME gtest_vector_tests COMMAND gtest_vector_tests)
        
        add_executable(gtest_performance_tests
            tests/test_performance.cpp
        )
        target_link_libraries(gtest_performance_tests vector GTest::gtest GTest::gtest_main)
        add_test(NAME gtest_performance_tests COMMAND gtest_performance_tests)
        
        add_executable(gtest_allocator_tests
            tests/test_allocator.cpp
        )
        target_link_libraries(gtest_allocator_tests vector GTest::gtest GTest::gtest_main)
        add_test(NAME gtest_allocator_tests COMMAND gtest_allocator_tests)
    endif()
    
    # Simple test framework (no external dependencies)
    # Create separate executables for each test file
    
    # Functional tests
    add_executable(vector_functional_tests
        tests/simple_test.cpp
    )
    target_link_libraries(vector_functional_tests vector)
    add_test(NAME vector_functional_tests COMMAND vector_functional_tests)
    
    # Allocator tests
    add_executable(vector_allocator_tests
        tests/simple_allocator_test.cpp
    )
    target_link_libraries(vector_allocator_tests vector)
    add_test(NAME vector_allocator_tests COMMAND vector_allocator_tests)
    
    # Performance tests
    add_executable(vector_performance_tests
        tests/simple_performance_test.cpp
    )
    target_link_libraries(vector_performance_tests vector)
    add_test(NAME vector_performance_tests COMMAND vector_performance_tests)
    
    # Benchmark executable
    add_executable(vector_benchmark
        tests/simple_benchmark.cpp
    )
    target_link_libraries(vector_benchmark vector)
endif()

# Examples
add_executable(example_basic examples/basic_usage.cpp)
target_link_libraries(example_basic vector)

add_executable(example_custom_allocator examples/custom_allocator.cpp)
target_link_libraries(example_custom_allocator vector)

# Installation
install(TARGETS vector
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)