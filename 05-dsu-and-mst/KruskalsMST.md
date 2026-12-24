# Kruskal's Algorithm (MST)

## What Is Given (Problem Statement)
- `n` nodes (cities).
- A list of undirected weighted edges `{u, v, wt}` (possible cables and their costs).
- Goal: pick **`n-1` edges** that connect **ALL `n` nodes** with **no cycles** and the **minimum possible total weight** — that's a **Minimum Spanning Tree (MST)**.

## Core Intuition
Literally the simplest greedy idea ever:
> **Sort all edges cheapest → most expensive. Keep taking the cheapest edge as long as it doesn't make a cycle!**

How do we check *"does edge `(u, v)` make a cycle?"* in `~O(1)`?  
With **DSU**!
- If `findUPar(u) != findUPar(v)` → different groups → **safe**, take the edge and merge them!
- If `findUPar(u) == findUPar(v)` → already connected → **skip** (would form a cycle).

## Tiny Dry Run
`n=4`, edges: `(0,1,1)`, `(1,2,4)`, `(0,2,2)`, `(2,3,3)`, `(1,3,5)`

1. **Sort by weight:** `(0,1,1)`, `(0,2,2)`, `(2,3,3)`, `(1,2,4)`, `(1,3,5)`
2. Take `(0,1,1)` → different bosses → merge `{0,1}`, `mstWt=1`, `edgesUsed=1`.
3. Take `(0,2,2)` → different bosses → merge `{0,1,2}`, `mstWt=3`, `edgesUsed=2`.
4. Take `(2,3,3)` → different bosses → merge `{0,1,2,3}`, `mstWt=6`, `edgesUsed=3 == n-1` → **STOP!**

Total MST weight = **`6`**. *(Notice `(1,2,4)` and `(1,3,5)` weren't even needed!)*

## Notes & Gotchas
- **Disconnected graph:** if `edgesUsed != n-1` after the loop, the graph wasn't fully connected — no single spanning tree exists (you get a *Minimum Spanning Forest* instead).
- **Negative weights:** works completely fine! (Cycles don't break greedy MST when there's a fixed `n-1` edge pick — skipping cycles always stops loops.)
- **Maximum Spanning Tree:** just sort edges **descending** (`a[2] > b[2]`)!
- **Great for sparse graphs:** uses edge list directly, super easy to write once you know DSU.

## Complexity
- **Time:** `O(E log E)` (sorting dominates; DSU ops are basically `O(1)` each).
- **Space:** `O(V)`.
