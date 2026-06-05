# CS300 HW1 - Playlist Manager

## Overview
This homework implements a **Doubly Linked List** data structure to manage a music playlist with full CRUD (Create, Read, Update, Delete) operations.

## Data Structure: Doubly Linked List
A doubly linked list is a linear data structure where each node contains:
- **Forward pointer**: points to the next song
- **Backward pointer**: points to the previous song
- **Song data**: ID, name, artist, duration, and play count

This allows efficient bidirectional traversal through the playlist.

## Key Features
- **ADD**: Insert new songs into the playlist with song ID, name, artist, and duration
- **REMOVE**: Delete songs from the playlist
- **PLAY**: Mark songs as played and track play count
- **SEARCH**: Find songs by ID or other attributes
- **NAVIGATE**: Move forward and backward through the playlist
- **CURRENT TRACK**: Track which song is currently playing

## Complexity Analysis
| Operation | Time Complexity |
|-----------|-----------------|
| Add | O(1) at beginning/end, O(n) in middle |
| Remove | O(n) |
| Search by ID | O(n) |
| Forward/Backward Navigation | O(1) |

## Usage
The playlist maintains a head pointer (first song), tail pointer (last song), and a current song pointer for tracking playback position.
