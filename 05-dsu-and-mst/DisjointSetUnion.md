# Disjoint Set Union (DSU / Union-Find)

## What Is Given (Problem Statement)
You start with `n` separate nodes (each in its own group), and get a stream of two types of operations (in any order):
1. **Union `(u, v)`:** merge the group containing `u` with the group containing `v`.
2. **Find / Same `(u, v)`:** are `u` and `v` currently in the same group?

*(Real-world picture: friend circles — "A is friends with B", "B is friends with C", now ask "are A and C in the same circle?")*

## Core Intuition
Every group has **one leader** (ultimate parent / root).
- Initially, everyone is their own leader: `parent[i] = i`.
- Two nodes are in the **same group** iff `findUPar(u) == findUPar(v)`.
- To **merge** two groups, just connect one leader under the other!

### The Two Speed Hacks (Why It's Almost `O(1)`)
Without these, merging in a bad order makes a long skinny chain (`1->2->3->...->n`), making `findUPar` take `O(n)`.

1. **Path Compression** (inside `findUPar`):
   - While walking up to find the root, rewire **every node along the way** to point *directly* to the root!
   - `return parent[node] = findUPar(parent[node]);`
   - Next time you ask for any of them, it's **1 jump** straight to the leader!

2. **Union by Rank (or Size)** (inside `union`):
   - Always attach the **smaller** tree under the **bigger** tree — keeps the tree flat instead of growing tall chains.
   - **By Rank:** attach smaller `rank` (approx height) under larger `rank`. Only bump `rank++` when both ranks are **equal** (because attaching a strictly shorter tree doesn't increase the height!).
   - **By Size:** attach smaller `sz` (node count) under larger `sz`, and add `sz[bigger] += sz[smaller]`.

> **Rule:** pick **either** `unionByRank` **or** `unionBySize` for a DSU — don't call both on the same object!  
> `unionBySize` is usually handier in CP because `sz[findUPar(u)]` also gives you the **size of `u`'s component** for free.

## Bonus Uses in CP
- **Dynamic connected components:** edges added one by one, track `components--` every time `pu != pv`.
- **Cycle detection in undirected graphs:** if you try to add edge `(u, v)` and `findUPar(u) == findUPar(v)`, that edge creates a **cycle**! *(This is literally how Kruskal's skips cycles!)*
- **Dynamic vs static:** for a fixed graph where nothing changes, BFS/DFS works; when edges arrive dynamically or you process them sorted (Kruskal's), use DSU.

## Complexity
- **Time:** `O(α(n))` amortized per operation (inverse Ackermann — effectively **`O(1)`**, never > 4 for any realistic `n`).
- **Space:** `O(n)`.
