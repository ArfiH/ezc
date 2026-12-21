
# EZC

A compiler written from scratch in C++20.

## Features

- [ ] Lexer
- [ ] Parser
- [ ] Abstract Syntax Tree
- [ ] Semantic Analysis
- [ ] Code Generation
- [ ] Assembly and Linking

## Requirements

- C++20 compiler
- CMake
- Ninja

## Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

cmake --build build
```

## Run

```bash
./build/hydrogen
```
