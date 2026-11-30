# ORBA DB

### Engineered for Data.

ORBA DB is an open-source database engine being developed from scratch using modern C++20.

## Project Goals

Build an independent database engine with its own storage management, SQL processing, indexing, query execution, and transaction management.

## Technology Stack

- C++20
- GCC
- CMake
- Git and GitHub

## Architecture

- Core Engine
- Storage Manager
- Page Manager
- Record Manager
- SQL Lexer and Parser
- Query Execution Engine
- Indexing Engine
- Transaction Manager
- Write-Ahead Logging and Recovery

## Current Progress

- [x] Development environment configured
- [x] Initial C++20 project created
- [x] CMake build system configured
- [x] First executable compiled successfully
- [ ] Core database architecture
- [ ] Persistent storage engine
- [ ] SQL processing

## Build Instructions

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build