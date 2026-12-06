# minlib (`DSA-min-Library`)

A C++17 header-only Data Structures and Algorithms library implemented from scratch in Visual Studio, focusing on RAII, move semantics, explicit memory management, and thorough unit verification.

## Design Standards & Architecture

- **Standard & Layout:** C++17 header-only library (`#pragma once`) designed for direct inclusion in C++ projects.
- **Memory & Object Lifetime:** Built around **RAII**, move semantics, and careful lifetime/ownership handling (following the Rule of Five principles where manual/custom resource management applies).
- **Zero External Runtime Dependencies:** Relies on standard C++ headers without requiring external frameworks for core data structures.

## Implemented Data Structures

- **Linear & Sequence Structures**
  - `HandMadeVector` — Custom dynamic array implementation
  - `LinkedList` — Singly linked list
  - `CircularList` — Circular linked structure
  - `LinkedListBasedStack` — LIFO stack built on linked nodes
  - `LinkedListBasedQueue` — FIFO queue built on linked nodes
  - `LinkedListBasedDeque` — Double-ended queue built on linked nodes
  - `LinkedListBasedPriorityQueue` — Priority queue built on linked nodes
- **Hash Tables**
  - `ChainingHashTable` — Hash table using chaining for collision resolution
  - `OpenAddressingHashTable` — Open addressing hash table supporting `LINEAR`, `QUADRATIC` (triangular probing), and `DOUBLE` hashing probe strategies, `State::DELETED` tombstones, and automatic rehashing above a `0.75` load factor
- **Trees & Graphs**
  - `BinaryTree` — Binary tree structure
  - `Graph` — Graph representation

## Getting Started (Visual Studio on Windows)

1. Clone or download the repository (`DSA-min-Library`).
2. Open your C++17 project in **Visual Studio** and ensure the C++ language standard is set to **C++17** or later (**Project Properties -> C/C++ -> Language -> C++ Language Standard**).
3. Include the desired `.hpp` header files directly in your source files or test harness (`DsaMinLib.cpp`).

## Testing & Verification

Each data structure is validated with dedicated test functions and `assert`-based checks covering empty/edge states, insertions, updates, removals, re-insertion after deletion, capacity growth/rehashing, and collision behavior.

## Roadmap & Notes

- All structures are verified and pushed to the repository (`master` branch).
- Future polish may include organizing headers into dedicated subdirectories, adding even more edge-case benchmarks, and expanding documentation examples.
