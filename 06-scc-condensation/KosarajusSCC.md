# Kosaraju's Algorithm (SCC)

## What Is an SCC (Strongly Connected Component)?
Only for **directed graphs**.  
An **SCC** is a **maximal island where every node can round-trip to every other node** (there's a directed path `A -> B` AND `B -> A`).

Two important points to never forget:
1. **It's NOT just "the largest single simple cycle" — overlapping cycles merge together!**
   - Example: two triangles sharing node `0`: `0->1->2->0` and `0->3->4->0`.
   - No single simple cycle visits all 5 nodes (you'd pass through `0` twice).
   - **Yet `{0,1,2,3,4}` is ONE SCC**, because `1->2->0->3->4` and `4->0->1` — everyone can round-trip to everyone!
2. **A single node with no cycle** is still its own SCC of size `1` (it can trivially reach itself).

## What Is Given (Problem Statement)
- `n` nodes (`0..n-1`) and a directed adjacency list `adj`.
- Goal: partition all nodes into their SCCs (count them, or list which nodes belong to which SCC).

## Core Intuition (Why Reversing Edges Works!)
Think of the graph as SCC islands connected by one-way bridges:
```
SCC1  --->  SCC2  --->  SCC3
```
Why can't we just run normal DFS on `adj`?  
Because if you start in `SCC1`, DFS **crosses the bridge into `SCC2` and `SCC3`**, lumping everyone together!

Kosaraju fixes that in **3 clean steps**:
1. **Pass 1 — Post-order DFS (same as topo sort!):**
   - No matter where DFS starts, `SCC3` finishes first, `SCC2` next, and **`SCC1` (source island) finishes last**.
2. **Reverse EVERY edge (blindly!):**
   - We **don't** know beforehand which edges are inside a cycle vs bridges between SCCs — and we don't need to!
   - **Inside any SCC:** everyone could already reach everyone both ways, so flipping arrows doesn't break anything.
   - **Between two SCCs:** the bridge was only one-way (`SCC1 -> SCC2`, no way back), so flipping turns it into a **wall** (`SCC1 <- SCC2`) **automatically**!
     ```
     SCC1  <---  SCC2  <---  SCC3
     ```
3. **Pass 2 — DFS on `revAdj` in reverse finish order:**
   - Start at the node that finished **last** (inside `SCC1`).
   - Because `SCC1 <--- SCC2` points *inward* now, DFS is **trapped inside `SCC1`** — it grabs ALL of `SCC1` and can't leak out!
   - Next unvisited node is in `SCC2`: `SCC1` is already visited, and `SCC2 <--- SCC3` blocks leaking into `SCC3` → grabs ALL of `SCC2`!
   - Repeat until done. Every DFS call returns **one exact SCC**!

## Free Bonus
The `sccs` vector is automatically generated in **topological order** of the condensation DAG (`SCC1, SCC2, SCC3`)!

## Complexity
- **Time:** `O(V+E)` (just 2 DFS passes + reversing edges).
- **Space:** `O(V+E)` (because we build `revAdj`).
