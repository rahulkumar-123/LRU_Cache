cmake_minimum_required(VERSION 3.10)
project(LRUCache)

# Set C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags for optimization and warnings
if(MSVC)
    add_compile_options(/W4 /WX /O2)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
    # Enable thread support on Linux/Unix
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Test executable
add_executable(test_lru_cache test_lru_cache.cpp)
if(NOT MSVC)
    target_link_libraries(test_lru_cache pthread)
endif()

# Example executable
add_executable(example_usage example_usage.cpp)
if(NOT MSVC)
    target_link_libraries(example_usage pthread)
endif()

# Set output directory
set_target_properties(test_lru_cache example_usage PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Add custom target for running tests
add_custom_target(run_tests
    COMMAND ${CMAKE_BINARY_DIR}/bin/test_lru_cache
    DEPENDS test_lru_cache
    COMMENT "Running LRU Cache tests..."
)

# Add custom target for running examples
add_custom_target(run_examples
    COMMAND ${CMAKE_BINARY_DIR}/bin/example_usage
    DEPENDS example_usage
    COMMENT "Running LRU Cache examples..."
)

# Add custom target to run all
add_custom_target(run_all
    DEPENDS run_tests run_examples
    COMMENT "Running all tests and examples..."
)

# Print build configuration
message(STATUS "LRU Cache Engine")
message(STATUS "================")
message(STATUS "CMAKE_CXX_COMPILER: ${CMAKE_CXX_COMPILER}")
message(STATUS "CMAKE_CXX_STANDARD: ${CMAKE_CXX_STANDARD}")
message(STATUS "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
