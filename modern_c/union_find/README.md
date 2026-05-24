# Disjoint-Set Forest (Union-Find) in Modern C

This repository contains a high-performance implementation of the **Disjoint-Set Union (DSU)** data structure, also known as a Union-Find forest. This project was developed focusing on low-level memory efficiency, path optimization, and defensive programming in C17.

## Characteristics

* **Path Compression Optimization**: Implements `find_compress` to flatten the forest structure during lookups, achieving nearly constant time complexity $O(\alpha(n))$ for subsequent operations.
* **Iterative Implementation**: All traversal functions are implemented iteratively to prevent stack overflow and ensure maximum performance in memory-constrained environments.
* **Memory Efficiency**: The entire forest is represented using a single array of indices, utilizing `SIZE_MAX` as a sentinel value for root nodes to indicate a unitary partition.
* **Defensive Programming**: Extensive use of `assert` to validate memory boundaries and prevent segmentation faults during complex tree traversals.

## Technical Implementation

Unlike traditional tree structures that rely on pointer-based nodes, this implementation uses an **Indexed Pointer** approach within a single `size_t` array.



### Core Functions

1.  **`forest_init`**: Initializes $n$ disjoint sets where each element is its own root.
2.  **`find`**: Iteratively traverses the path to the root of a set.
3.  **`find_replace`**: A versatile utility to redirect paths within the forest.
4.  **`find_compress`**: The core optimization that re-links nodes in a path directly to the root.
5.  **`union_elements`**: Merges two sets by linking their respective roots.

##  Building and Running

To compile the project on a Linux environment (tested on Debian 13) using `gcc`:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -O2 -o union_find union_find.c
./union_find
