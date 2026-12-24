# Simple Eulerian Circuit Check (Undirected)

## Problem Statement
Given an undirected graph, just answer **YES / NO**: does it have an **Eulerian Circuit** (use every edge once and return to the start)?

## The 2 Rules
1. **Every node has even degree** (`adj[i].size() % 2 == 0`).
   - Why? Every time you pass through a node, you enter on 1 edge and leave on 1 edge (burns 2 edges). Even the start/end node leaves at the beginning and enters at the end (still pairs up!).
2. **All nodes with edges (`degree > 0`) are connected** (1 DFS from any node with an edge visits all other nodes that have edges).
   - Isolated nodes (degree `0`) have no edges to cover, so ignore them!

> For **Eulerian Path** (different start & end): allow **exactly 2** odd-degree nodes instead of `0`.  
> To actually **construct** the path, use Hierholzer's (`HierholzersUndirected.cpp`).

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V)`
