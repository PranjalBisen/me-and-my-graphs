# Dinic's Max-Flow Algorithm

## What Is Given (Problem Statement)
- `n` nodes (`0..n-1`), directed pipes `u -> v` each with a **capacity** `cap` (max water/sec).
- A **source `s`** (water tap) and a **sink `t`** (drain).
- Goal: find the **maximum total water/sec** that can flow from `s` to `t` without exceeding any pipe's capacity.

---

## The ONE Secret Trick: Residual (Undo) Edge
Suppose a greedy first path picks the "wrong" middle pipe:
```
s -> A (1),   A -> B (1),   B -> t (1)
s -> B (1),   A -> t (1)
```
If your first path greedily takes the **diagonal** path `s -> A -> B -> t`:
- Now `A -> B` is full (`cap=0`), `s -> A` is full, `B -> t` is full!
- **Wait:** `s -> B` and `A -> t` are still empty — we are stuck at flow = `1`, even though the real answer is **`2`** (`s->A->t` and `s->B->t`)!

### How the Reverse (Undo) Edge Fixes This Magic
For every pipe `u -> v` (capacity `cap`), add a hidden **reverse pipe `v -> u` (initial capacity `0`)**.  
When we push `1` unit along `A -> B`:
- Forward `A -> B`: `1 - 1 = 0`
- Reverse `B -> A`: `0 + 1 = 1` *(we now have 1 unit of "undo credit"!)*

Now a second path can walk: **`s -> B -> A -> t`**!
- Walking `B -> A` literally **cancels** the earlier `A -> B` mistake!
- Net result: `s -> A -> t` (1) AND `s -> B -> t` (1) = **total flow `2`**!

> **That's the entire reason max-flow works.** Without reverse edges, greedy gets stuck at 1. With reverse edges, every bad decision can be undone!

---

## How Dinic's Runs Fast (Just BFS + DFS!)
1. **BFS (`level[]`):** build layers from `s` using only edges with leftover `cap > 0`:
   - `level[s] = 0`, neighbors get `1`, their neighbors get `2`, etc.
   - If `t` is unreachable (`level[t] == -1`) → **DONE!** Return `maxFlow`.
2. **DFS (`ptr[]`):** push as much flow as possible from `s` to `t`, **only moving down one layer at a time** (`level[e.to] == level[node] + 1`).
   - Whenever you push `tr` flow along edge `e`:
     - `e.cap -= tr`
     - `adj[e.to][e.rev].cap += tr` *(give `tr` undo credit!)*
   - **Current-arc optimization (`int &i = ptr[node]`):** if edge `i` is full or leads to a dead end, `ptr[node]` moves past it and **never re-checks it** during this BFS phase!
3. Repeat step 1 → step 2 until `bfs` returns `false`.

## Notes & Gotchas
- **Undirected pipe `(u, v, cap)`:** either call `addEdge(u,v,cap)` AND `addEdge(v,u,cap)`, or just set `bwd.cap = cap` instead of `0`.
- **Self-loops (`u == v`):** skipped in `addEdge` (never useful for flow, and would break `rev` indexing).
- **`rev` index:** `fwd.rev` stores the exact position of `bwd` inside `adj[v]` so updating the undo edge is `O(1)`.
- **Remember:** `dinicMaxFlow` modifies `adj`'s capacities in place! (And that modified `adj` is **literally** what Min-Cut reads next!)

## Complexity
- **General graph:** `O(V^2 * E)` worst case (very fast in practice).
- **Unit capacity / Bipartite matching:** `O(E * sqrt(V))`!
- **Space:** `O(V+E)`.
