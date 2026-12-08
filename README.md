# N-ary Tree Locking System

A C++17 implementation of a hierarchical locking system using an N-ary tree. The system supports lock, unlock, and upgrade operations while enforcing ancestor-descendant locking constraints.

## Overview

Hierarchical locking is useful in systems where resources are organized in parent-child relationships, such as file systems, database structures, and resource management systems.

This project implements a tree-based locking mechanism that allows users to acquire and release locks while maintaining consistency across the tree hierarchy.

**Project Status:** Initial Development

## Core Operations

### 1. Lock

`lock(node, userId)`

Locks a node if:
- The node is not already locked.
- No ancestor is locked.
- No descendant is locked.

### 2. Unlock

`unlock(node, userId)`

Unlocks a node only if:
- The node is currently locked.
- The requesting user owns the lock.

### 3. Upgrade Lock

`upgradeLock(node, userId)`

Upgrades descendant locks to an ancestor lock if:
- The target node is not locked.
- No ancestor of the target is locked.
- At least one descendant is locked.
- All locked descendants belong to the requesting user.

On success, descendant locks are released and the target node becomes locked.

## Technology Stack

| Category | Technologies |
|---|---|
| Programming Language | C++ |
| Standard | C++17 |
| Data Structures | N-ary Tree, Vector, Hash Map |
| Memory Management | Smart Pointers |
| Build System | CMake |
| Testing | C++ Assertions |

## Project Structure

```text
.
├── include/
│   ├── tree_node.hpp
│   └── locking_tree.hpp
├── src/
│   ├── tree_node.cpp
│   ├── locking_tree.cpp
│   └── main.cpp
├── tests/
│   └── test_lock.cpp
├── examples/
│   └── sample_input.txt
├── docs/
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/Yug2812/N-ary-Tree-Locking-System.git

cd N-ary-Tree-Locking-System
```

### 2. Build the Project

```bash
cmake -S . -B build
cmake --build build
```

### 3. Run the Application

```bash
./build/tree_locking_system
```

### 4. Run Unit Tests

```bash
ctest --test-dir build --output-on-failure
```

## Input Format

The program accepts:

1. `N` – Number of tree nodes.
2. `M` – Maximum number of children per node.
3. `Q` – Number of queries.
4. `N` unique node names in breadth-first order.
5. `Q` queries in the format:

```text
operation_type node_name user_id
```

Operation types:

- `1` – Lock
- `2` – Unlock
- `3` – Upgrade

### Example Input

```text
7 2 5
World Asia Africa China India SouthAfrica Egypt
1 China 9
1 India 9
3 Asia 9
2 India 9
2 Asia 9
```

### Expected Output

```text
true
true
true
false
true
```

## Complexity Analysis

Let:

- `N` = Number of nodes.
- `H` = Height of the tree.

| Operation | Time Complexity |
|---|---|
| Lock | O(N) worst case |
| Unlock | O(1) |
| Upgrade | O(N) worst case |
| Node lookup | O(1) average |

The current implementation uses recursive descendant traversal for checking and collecting locked nodes.

## Development Roadmap

- [x] Initialize project structure.
- [x] Add tree node representation.
- [x] Implement lock operation.
- [x] Implement unlock operation.
- [x] Implement upgrade operation.
- [x] Add command-line interface.
- [ ] Add comprehensive edge-case tests.
- [ ] Optimize descendant lock tracking.
- [ ] Analyze concurrent locking scenarios.
- [ ] Explore thread-safe synchronization.
- [ ] Benchmark locking operations.

## Concurrency Considerations

The current implementation is sequential and does not guarantee thread safety.

Future development will explore mutex-based synchronization, read-write locks, atomic operations, race-condition prevention, and safe concurrent access to independent tree nodes.

## Concepts Demonstrated

- N-ary Tree Data Structure
- Tree Traversal
- Hash Map
- Hierarchical Locking
- Resource Management
- C++ Smart Pointers
- Algorithm Complexity Analysis
- Concurrency Concepts

## Author

**Yug Hiranandani**

GitHub: [@Yug2812](https://github.com/Yug2812)

---

*Built with C++17 and Data Structures & Algorithms principles.*