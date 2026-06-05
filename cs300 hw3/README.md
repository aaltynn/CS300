# CS300 HW3 - Hash Table

## Overview
This homework implements a **Hash Table** data structure designed to efficiently store and retrieve QR code data using a hash function and linear probing for collision resolution.

## Data Structure: Hash Table
A hash table uses an array of hash entries where each entry can be in one of three states:
- **ACTIVE**: Contains valid data
- **EMPTY**: Never contained data
- **DELETED**: Previously contained data but was removed

## Key Features
- **INSERT**: Add QR code patterns to the hash table
- **REMOVE**: Delete QR codes while maintaining lazy deletion (mark as DELETED)
- **FIND**: Retrieve QR codes using the hash function
- **COLLISION HANDLING**: Uses linear probing to resolve hash collisions
- **DYNAMIC SIZING**: Hash table grows/shrinks based on load factor

## Hash Function
The hash function takes a QR code pattern (8-element array) and maps it to a table position using modulo arithmetic.

## Complexity Analysis
| Operation | Time Complexity (Average) | Worst Case |
|-----------|---------------------------|-----------|
| Insert | O(1) | O(n) |
| Remove | O(1) | O(n) |
| Find | O(1) | O(n) |

## Why Hash Tables?
- **Fast lookups**: Average O(1) insertion, deletion, and search
- **Space efficient**: Only stores the data being indexed
- **Practical performance**: Much faster than linear search through arrays

## QR Code Context
QR codes are 2D barcodes. Each QR code pattern is represented as an array of integer values, and the hash table efficiently manages a large collection of these codes.
