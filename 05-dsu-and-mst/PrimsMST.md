# Prim's Algorithm (MST)

## What Is Given (Problem Statement)
- `n` nodes (`0..n-1`).
- An undirected weighted adjacency list `adj[u] = {{v, wt}, ...}`.
- Goal: same **Minimum Spanning Tree (MST)** as Kruskal's — connect all `n` nodes with `n-1` edges, no cycles, minimum total weight.

## Core Intuition
Instead of sorting all edges globally (Kruskal's), Prim's **grows ONE tree outward from node `0`**:
> *"At every step, grab the **cheapest single edge** that connects any node inside my tree to any node **not yet in my tree**."*

## The One-Line Difference vs Dijkstra
Prim's looks almost identical to Dijkstra — don't mix them up!
- **Dijkstra** pushes **`{dist[it] + wt, node}`** *(total distance from `src`)*.
- **Prim's** pushes **`{wt, node}`** *(just the single edge cost to plug `node` into our tree)*.

## Important Gotcha: Mark `vis[it]=1` on POP, Not on Push!
- You might discover node `v` first through an expensive edge `{10, v}` and push it to `pq`.
- Later, another node inside your tree might see a cheaper edge `{2, v}` and push `{2, v}` too.
- Because we only mark `vis[v]=1` when **popping**, `{2, v}` pops first, claims `v`, and adds `2` to `mstWt`.
- When `{10, v}` pops later, `if(vis[v]) continue;` throws it away!

## Kruskal's vs Prim's (When to Use Which)
- **Kruskal's:** jumps around anywhere in the graph picking cheapest edges, merging small islands with DSU. Super nice for **sparse graphs** or when you're already given an **edge list**.
- **Prim's:** stays in **one growing blob** starting at `0`, always pulling the cheapest wire leaving the blob. Super nice for **dense graphs** or when you're already given an **adjacency list**.
- **Both** handle **negative edge weights** cleanly (`vis[]` in Prim's and DSU in Kruskal's both prevent cycles).

## Complexity
- **Time:** `O(E log V)` *(same as `O(E log E)` since `E <= V^2`)*.
- **Space:** `O(V+E)`.
