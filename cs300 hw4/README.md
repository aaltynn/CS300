# CS300 HW4 - Network Repair

## Overview
This homework implements a **Network Repair System** that uses **Disjoint Set Union (DSU)** and **Binary Heap** data structures to optimize network repair request management and determine which repairs are needed to maintain network connectivity.

## Data Structures

### 1. Disjoint Set Union (DSU)
Also known as Union-Find, this structure efficiently manages a set of elements partitioned into disjoint subsets.

**Key Operations:**
- **find(x)**: Determine which component element x belongs to
- **unite(x, y)**: Merge the components containing x and y
- **connected(x, y)**: Check if x and y are in the same component

**Applications:**
- Detecting network connectivity
- Identifying disconnected regions
- Minimum Spanning Tree algorithms

### 2. Binary Heap
A complete binary tree where each parent node has a priority greater than or equal to its children (max-heap or min-heap).

**Key Operations:**
- **insert(x)**: Add a repair request with O(log n) complexity
- **extractTop()**: Retrieve the highest priority repair request with O(log n) complexity
- **percolateUp/Down**: Maintain heap property during insertions and deletions
- **update()**: Modify priority of existing repair requests

## Repair Request Priority
Repair requests are prioritized by:
1. **Urgency** (higher is more urgent)
2. **Cost** (lower cost preferred if same urgency)
3. **ID** (alphabetical order as tiebreaker)

## Key Features
- **REQUEST MANAGEMENT**: Store and prioritize network repair requests
- **PRIORITY ORDERING**: Highest urgency repairs processed first
- **CONNECTIVITY**: Use DSU to determine which repairs restore connectivity
- **OPTIMIZATION**: Balance urgency and cost for efficient repairs

## Complexity Analysis
| Operation | Time Complexity |
|-----------|-----------------|
| Insert (Heap) | O(log n) |
| Extract Top | O(log n) |
| Update Priority | O(log n) |
| Find (DSU) | O(α(n))* |
| Unite (DSU) | O(α(n))* |

*α(n) is the inverse Ackermann function, effectively constant for practical purposes

## Real-World Application
This system models network repair scenarios where you need to:
- Prioritize urgent repairs over less critical ones
- Minimize repair costs when possible
- Ensure network connectivity is restored efficiently
