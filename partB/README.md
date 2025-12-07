# Part B: Longest Increasing Influence Path

## Overview
This part implements a dynamic programming algorithm to find the longest chain of influence in a social network where each user's influence score strictly increases along the chain.

## Algorithm
- **Type**: Dynamic Programming with Memoization
- **Approach**: DFS with memoization on a directed acyclic subgraph
- **Complexity**: O(V + E) time, O(V) space
- **Constraint**: Influence must strictly increase between adjacent nodes

## Requirements
- C++17 compatible compiler
- Data files from Part A plus `social-network-proj-influences.txt`

## Compilation
```bash
cd partB
mkdir build
cd build
cmake ..
make