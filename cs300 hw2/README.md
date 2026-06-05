# CS300 HW2 - Quadtree

## Overview
This homework implements a **Quadtree** spatial indexing data structure used to efficiently organize and query 2D points in a 2D Cartesian plane.

## Data Structure: Quadtree
A Quadtree recursively subdivides a 2D space into four equal quadrants:
- **NE** (Northeast)
- **NW** (Northwest)
- **SW** (Southwest)
- **SE** (Southeast)

Each node stores a point with coordinates (x, y) and an ID, along with pointers to its four children representing subdivided regions.

## Key Features
- **ADD/INSERT**: Insert 2D points with unique identifiers into the tree based on spatial coordinates
- **FIND**: Locate points by their ID
- **RANGE QUERY**: Find all points within a specified radius of a query point
- **NEAREST NEIGHBOR**: Find the closest point to a given query location
- **PRETTY PRINT**: Visualize the tree structure

## Complexity Analysis
| Operation | Time Complexity (Average) | Space Complexity |
|-----------|---------------------------|------------------|
| Insert | O(log n) | O(n) |
| Find | O(log n) | - |
| Range Query | O(n) | - |
| Nearest Neighbor | O(log n) | - |

## Applications
- Geographic information systems (GIS)
- 2D collision detection in games
- Image processing and compression
- Point cloud management
