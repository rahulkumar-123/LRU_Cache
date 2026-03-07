cmake_minimum_required(VERSION 3.10)
project(LRUCache)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# crank up warnings just in case
if(MSVC)
    add_compile_options(/W4 /WX /O2)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread") # needed for linux test runner
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# tests
add_executable(test_lru_cache test_lru_cache.cpp)
if(NOT MSVC)
    target_link_libraries(test_lru_cache pthread)
endif()

# usage example
add_executable(example_usage example_usage.cpp)
if(NOT MSVC)
    target_link_libraries(example_usage pthread)
endif()

# just dump everything into bin so the root dir stays clean
set_target_properties(test_lru_cache example_usage PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# helper targets that save time typing
add_custom_target(run_tests
    COMMAND ${CMAKE_BINARY_DIR}/bin/test_lru_cache
    DEPENDS test_lru_cache
)

add_custom_target(run_examples
    COMMAND ${CMAKE_BINARY_DIR}/bin/example_usage
    DEPENDS example_usage
)

add_custom_target(run_all
    DEPENDS run_tests run_examples
)
