cmake_minimum_required(VERSION 3.16)
project(MathLibrary VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Core library sources
file(GLOB_RECURSE CORE_SOURCES "src/core/*.cpp")
file(GLOB_RECURSE EXAMPLE_SOURCES "src/examples/*.cpp")

# Create the main executable
add_executable(math_examples 
    src/main.cpp
    ${CORE_SOURCES}
    ${EXAMPLE_SOURCES}
)

# Create the demo executable
add_executable(math_demo
    src/demo.cpp
    ${CORE_SOURCES}
    ${EXAMPLE_SOURCES}
)

# Compiler flags for optimization and warnings
target_compile_options(math_examples PRIVATE
    -Wall -Wextra -O2
)

target_compile_options(math_demo PRIVATE
    -Wall -Wextra -O2
)

# Optional: Add testing support
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    # Add test subdirectory if you create one later
endif()

# Optional: Find and link math library
find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(math_examples ${MATH_LIBRARY})
    target_link_libraries(math_demo ${MATH_LIBRARY})
endif()