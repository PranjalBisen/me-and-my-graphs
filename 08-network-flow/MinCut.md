# Min-Cut (Residual Reachability)

## What Is Given (Problem Statement)
- Same directed pipe graph with capacities `cap`, source `s`, and sink `t`.
- Goal: cut the **minimum total capacity** of edges so that **`s` can no longer reach `t`**.

## Core Intuition (Max-Flow = Min-Cut!)
After `dinicMaxFlow(s,t,adj)` finishes, **no path with leftover `cap > 0` exists from `s` to `t`** (otherwise Dinic wouldn't have stopped!).

Now do **one simple BFS from `s`** walking only edges with leftover **`cap > 0`**:
- Every node you reach gets `vis[node] = 1` (the **`s` side**).
- Every node you can't reach stays `vis[node] = 0` (the **`t` side**).

Look at every **original edge `u -> v`** crossing from the `s` side (`vis[u]==1`) to the `t` side (`vis[v]==0`):
1. Its remaining capacity **must be `0`** (if it had `cap > 0`, BFS would have crossed it and marked `v` as `1`!).
2. It is **100% full**, carrying real flow from `s`'s side to `t`'s side.
3. No edge going back from `t`'s side to `s`'s side carries any net flow (otherwise its reverse undo edge would have `cap > 0`, so BFS would have crossed back!).

So the sum of capacities of those exact crossing edges **equals `maxFlow`** — and it's **guaranteed** to be the smallest possible cut!

## Steps (Literally 15 Lines After Dinic!)
1. Run `dinicMaxFlow(s,t,adj)` (which leaves final residual capacities inside `adj`).
2. Run 1 BFS from `s` moving only along edges with `e.cap > 0` to fill `vis[]`.
3. Loop through your saved list of original edges `origEdges`:
   - **Directed graph:** if `vis[u] && !vis[v]` → add `{u, v}` to `cut`.
   - **Undirected graph:** if `vis[u] != vis[v]` → add `{u, v}` to `cut`.

## Why Pass `origEdges`?
Because `adj` also holds fake **reverse (undo) edges**! Looping over `origEdges` ensures you only report real edges from the input.

## Classic Problem Tip
Whenever a problem asks *"minimum roads to block so police can't catch thief"* (CSES *Police Chase*), *"minimum walls/pipes to remove"*, or *"split nodes into two sides (keep/drop) minimizing penalty"* → **Max-Flow / Min-Cut!**

## Complexity
- **Time:** `O(V+E)` (after Dinic runs).
- **Space:** `O(V)`.
