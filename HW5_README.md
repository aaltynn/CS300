# CS300 HW5 - Algorithms Methodology & Time Complexity

## Overview
This homework focuses on the **theoretical foundations** of algorithm design and analysis. Students learn to analyze algorithm performance, understand complexity bounds, and apply optimization techniques.

## Core Concepts

### 1. Algorithm Complexity Analysis

#### Big-O Notation (Asymptotic Upper Bound)
Describes the worst-case scenario - how the algorithm performs with the largest possible input.

**Common Complexities (from best to worst):**
- O(1) - **Constant**: Direct memory access, simple arithmetic
- O(log n) - **Logarithmic**: Binary search, balanced tree operations
- O(n) - **Linear**: Simple loops, linear search
- O(n log n) - **Linearithmic**: Merge sort, optimal sorting algorithms
- O(n²) - **Quadratic**: Nested loops, bubble sort, selection sort
- O(n³) - **Cubic**: Triple nested loops, some matrix operations
- O(2ⁿ) - **Exponential**: Recursive backtracking, combinatorial problems
- O(n!) - **Factorial**: Permutations, brute force algorithms

#### Other Notations
- **Θ (Theta)**: Tight bound - both upper AND lower bounds match
- **Ω (Omega)**: Asymptotic lower bound - best-case scenario
- **O (Big-O)**: Asymptotic upper bound - worst-case scenario

### 2. Time Complexity Analysis Rules

**Basic Rules:**
1. **Drop constants**: O(2n) = O(n), O(n/2) = O(n)
2. **Drop lower-order terms**: O(n² + n) = O(n²)
3. **For loops**: Multiply complexities of nested loops
4. **Sequential operations**: Add complexities

**Examples:**
```
for (int i = 0; i < n; i++) {        // O(n)
    for (int j = 0; j < n; j++) {    // O(n)
        cout << i << j;              // O(1)
    }
}
Result: O(n) * O(n) = O(n²)

for (int i = 0; i < n; i++) {        // O(n)
    cout << i;
}
for (int j = 0; j < n; j++) {        // O(n)
    cout << j;
}
Result: O(n) + O(n) = O(n)
```

### 3. Space Complexity Analysis
Analyzes how much **memory** an algorithm uses relative to input size.

**Examples:**
- **O(1)**: Sorting in-place (bubble sort)
- **O(n)**: Creating a new array of size n
- **O(log n)**: Recursion depth (binary search)
- **O(n²)**: 2D matrix of size n×n

### 4. Best, Average, and Worst Case

**Quick Sort Example:**
- **Best Case**: O(n log n) - when pivot divides array evenly
- **Average Case**: O(n log n) - typical performance
- **Worst Case**: O(n²) - when pivot is always smallest/largest

**Linear Search:**
- **Best Case**: O(1) - element at first position
- **Average Case**: O(n/2) = O(n) - element in middle
- **Worst Case**: O(n) - element at last position or not found

## Optimization Techniques

### 1. Divide and Conquer
Break problem into smaller subproblems, solve recursively, combine results.
- Examples: Merge Sort, Quick Sort, Binary Search
- Typical complexity: O(n log n)

### 2. Dynamic Programming
Store results of subproblems to avoid recomputation.
- Examples: Fibonacci, Knapsack Problem, Longest Common Subsequence
- Reduces exponential to polynomial time

### 3. Greedy Algorithms
Make locally optimal choices hoping to find global optimum.
- Examples: Dijkstra's algorithm, Kruskal's algorithm, Huffman coding
- Works well for certain problem types

### 4. Hash-based Optimization
Use hash tables for O(1) average lookup instead of O(n) linear search.
- Example: HW3 (Hash Table)
- Tradeoff: Uses O(n) extra space for O(1) average lookup

### 5. Data Structure Selection
Choose the right structure for your operations.
- Searching frequent? → Hash Table O(1) or BST O(log n)
- Insertion at ends? → Linked List O(1) or Deque
- Priority operations? → Binary Heap O(log n)
- Spatial queries? → Quadtree O(log n)

## Algorithm Classification

### By Design Paradigm
- **Brute Force**: Try all possibilities (simple but slow)
- **Divide and Conquer**: Recursively break down problems
- **Dynamic Programming**: Store and reuse subproblem solutions
- **Greedy**: Make locally optimal choices
- **Backtracking**: Explore all paths, prune invalid branches

### By Problem Domain
- **Sorting**: Arranging data in order
- **Searching**: Finding elements in data
- **Graph**: Traversal, shortest path, connectivity
- **String**: Pattern matching, compression
- **Geometric**: Spatial queries, computational geometry

## Practical Complexity Examples

### From Your Homeworks

| HW | Data Structure | Key Operation | Time | Space |
|---|---|---|---|---|
| HW1 | Linked List | Traverse all | O(n) | O(n) |
| HW2 | Quadtree | Nearest neighbor | O(log n) | O(n) |
| HW2 | Quadtree | Range query | O(n) | O(n) |
| HW3 | Hash Table | Insert/Search | O(1) avg | O(n) |
| HW4 | DSU | Find with path compression | O(α(n)) | O(n) |
| HW4 | Binary Heap | Insert/Delete | O(log n) | O(n) |

## How to Analyze Your Code

**Step 1**: Identify loops and recursive calls
**Step 2**: Count operations inside loops
**Step 3**: Multiply/add complexities appropriately
**Step 4**: Drop constants and lower-order terms
**Step 5**: Identify space usage (new arrays, recursion stack, etc.)

### Example Analysis
```cpp
void printPairs(int arr[], int n) {
    for (int i = 0; i < n; i++) {           // O(n)
        for (int j = i + 1; j < n; j++) {   // O(n)
            cout << arr[i] << "," << arr[j]; // O(1)
        }
    }
}
// Total: O(n²)

int binarySearch(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {                  // O(log n)
        int mid = left + (right - left) / 2; // O(1)
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}
// Total: O(log n)
```

## Amortized Analysis
Analyzes average cost of operations over a sequence, not per operation.

**Example**: Dynamic array resizing
- Individual insertions: O(n) worst case (when resizing)
- But amortized: O(1) because resizing is rare
- If capacity doubles, resizing happens every 2ⁿ insertions

## Key Takeaways
1. **Always analyze complexity** before choosing an algorithm
2. **Understand the tradeoffs** between time and space
3. **Big-O notation** is essential for scalable systems
4. **Right algorithm choice** can reduce complexity from O(n²) to O(n log n)
5. **Practice analysis** on different code patterns
6. **Context matters** - sometimes O(n²) is acceptable for small n

## Resources for Further Learning
- Study the **growth rates** of different complexities
- Compare algorithms for **sort operations** (bubble vs merge vs quick)
- Analyze **your implementations** from HW1-4 using these techniques
- Practice **complexity analysis** on coding interview problems

---
*CS300 Homework 5: Foundation for writing efficient, scalable software*
