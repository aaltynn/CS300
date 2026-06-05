# CS300 - Data Structures & Algorithms Overview

## Course Description
CS300 is a comprehensive course on **Data Structures and Algorithms** that covers essential concepts for computer science and software engineering. Students learn how to design efficient algorithms, analyze their performance, and implement fundamental data structures.

## Homeworks Summary

### HW1 - Playlist Manager (Doubly Linked List)
A music playlist application using a **doubly linked list** for efficient bidirectional traversal and manipulation of songs.
- **Skills**: Linear data structures, pointer manipulation, list operations
- **Time Complexity**: O(1) navigation, O(n) search
- **Location**: `cs300 hw1/`

### HW2 - Quadtree (Spatial Indexing)
A **quadtree** implementation for efficient 2D spatial queries including range searches and nearest neighbor detection.
- **Skills**: Recursive data structures, spatial indexing, geometric algorithms
- **Time Complexity**: O(log n) average operations, O(n) range queries
- **Location**: `33740-AltynJytdanova-hw2 (3)/`

### HW3 - Hash Table (Hash-based Storage)
A **hash table** implementation with linear probing for QR code storage and retrieval.
- **Skills**: Hashing, collision resolution, dynamic arrays
- **Time Complexity**: O(1) average case, O(n) worst case
- **Location**: `cs300 hw3/`

### HW4 - Network Repair (DSU + Binary Heap)
A network repair optimization system combining **Disjoint Set Union** and **Binary Heap** for prioritized request management.
- **Skills**: Union-Find algorithms, priority queues, greedy algorithms
- **Time Complexity**: O(log n) heap operations, O(α(n)) DSU operations
- **Location**: `cs300 hw4/`

### HW5 - Algorithms Methodology & Time Complexity
Theoretical foundations of algorithm design and complexity analysis.
- **Skills**: Big-O notation, algorithm analysis, optimization techniques
- **Location**: `HW5 (1).pdf`

## Key Concepts Covered

### Data Structures
- ✅ Linked Lists (singly and doubly)
- ✅ Trees (Quadtrees, Binary Trees)
- ✅ Hash Tables
- ✅ Sets (Disjoint Set Union)
- ✅ Heaps (Binary Heap)

### Algorithms
- ✅ Tree traversal and manipulation
- ✅ Hashing and collision resolution
- ✅ Union-Find algorithms
- ✅ Heap operations (insertion, deletion, percolation)
- ✅ Spatial queries (range search, nearest neighbor)

### Analysis Techniques
- ✅ Big-O Notation
- ✅ Space and time complexity
- ✅ Worst-case, average-case, and best-case analysis
- ✅ Amortized analysis

## Learning Progression
The homeworks are designed to build upon each other:
1. Start with basic **linear structures** (linked lists)
2. Move to **spatial structures** (trees)
3. Learn **hash-based** structures for fast lookup
4. Combine structures with **advanced algorithms** (DSU + Heap)
5. Master **algorithm analysis** (time complexity, optimization)

## General Complexity Reference

| Data Structure | Insert | Delete | Search | Space |
|---|---|---|---|---|
| Doubly Linked List | O(1)* | O(n) | O(n) | O(n) |
| Quadtree | O(log n) | O(log n) | O(log n) | O(n) |
| Hash Table | O(1)** | O(1)** | O(1)** | O(n) |
| Binary Heap | O(log n) | O(log n) | O(n) | O(n) |
| DSU | - | - | O(α(n)) | O(n) |

*At ends, O(n) in middle  
**Average case; O(n) worst case

## Files Structure
```
CS300/
├── cs300 hw1/              # Playlist (Linked List)
│   ├── playlist.cpp
│   └── README.md
├── 33740-AltynJytdanova-hw2 (3)/  # Quadtree
│   └── 33740-AltynJytdanova-hw2/
│       ├── Quadtree.cpp
│       ├── Quadtree.h
│       └── README.md
├── cs300 hw3/              # Hash Table
│   ├── HashTable (2).cpp
│   ├── HashTable (2).h
│   └── README.md
├── cs300 hw4/              # Network Repair (DSU + Heap)
│   ├── NetworkRepair.cpp
│   ├── NetworkRepair.h
│   ├── source.cpp
│   └── README.md
└── HW5 (1).pdf             # Algorithms & Complexity Theory
```

## Key Takeaways
- **Choose the right data structure** for your problem
- **Analyze time and space complexity** before implementing
- **Understand trade-offs** between different approaches
- **Optimize based on usage patterns** (insertion vs. search-heavy)
- **Big-O notation** is essential for scalability discussions

---
*Course: CS300 - Data Structures and Algorithms*
