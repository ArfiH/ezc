
cmake_minimum_required(VERSION 3.20)

project(EZC
    VERSION 0.1.0
    DESCRIPTION "A compiler written in C++"
    LANGUAGES CXX
)

# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler executable
add_executable(ezc
    src/main.cpp
    src/tokenizer.cpp
    src/code_generator.cpp
    src/parser.cpp
)

# Include directories
target_include_directories(ezc
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ezc PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
    )
endif()

# Testing
enable_testing()
