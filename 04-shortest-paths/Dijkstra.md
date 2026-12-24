# Dijkstra's Algorithm

## Problem Statement
Given a graph (directed or undirected) with **non-negative edge weights (`wt>=0`)** and a source node `src`, find the **shortest distance** from `src` to every other node.

## Core Intuition
Think of it as **BFS with a priority queue** (always expand the **closest unfinalized node** first).

Why is the closest node in the min-heap *guaranteed* to have its final shortest distance?
- Suppose `it` is popped with distance `d`, and `it` is the smallest distance left in the heap.
- Could some **other** path reach `it` later with a smaller distance?
- No! Any other path has to go through some other node currently in the heap with distance `>= d`, and then add **non-negative** edge weights (`>= 0`).
- So `>= d` + `(>= 0)` can **never** beat `d`!

That single property is why Dijkstra is **greedy** and **fast** — and why **one negative edge breaks it**.

## Tiny Dry Run
Edges: `0->1 (4)`, `0->2 (1)`, `2->1 (2)`, `1->3 (1)`, `2->3 (5)`  
Start: `dist=[0,INF,INF,INF]`, `pq={(0,0)}`

1. Pop `(0,0)`:
   - Push `(4,1)`, `(1,2)`. `dist=[0,4,1,INF]`.
2. Pop `(1,2)` (closest!):
   - `2->1`: `1+2=3 < 4` → update `dist[1]=3`, push `(3,1)`! *(old `(4,1)` is still sitting in `pq`)*
   - `2->3`: `1+5=6 < INF` → update `dist[3]=6`, push `(6,3)`.
   - `dist=[0,3,1,6]`.
3. Pop `(3,1)`:
   - `1->3`: `3+1=4 < 6` → update `dist[3]=4`, push `(4,3)`.
   - `dist=[0,3,1,4]`.
4. Pop `(4,1)` → **stale!** `4 > dist[1]` (`3`) → `continue`!
5. Pop `(4,3)` → no outgoing edges.
6. Pop `(6,3)` → **stale!** `6 > dist[3]` (`4`) → `continue`!

Final: `dist=[0,3,1,4]`.

## The `if(d>dist[it]) continue;` Line (Lazy Deletion)
`priority_queue` can't update or delete an old entry like `(4,1)` when we find a better `(3,1)`.
Instead, we just push `(3,1)` too. Later, when the outdated `(4,1)` finally bubbles to the top, `d > dist[it]` catches it and skips it in `O(1)`.

> Without that line, the algorithm still gives the right answer — it just wastes time re-relaxing edges from outdated distances (can cause TLE!).

## Why Negative Weights Break Dijkstra
Example: `0->1 (2)`, `0->2 (5)`, `2->1 (-10)`.
- Pops `(0,0)`, pushes `(2,1)` and `(5,2)`.
- Pops `(2,1)` **first** (looks closer!) and **assumes `dist[1]=2` is final**, expanding `1`'s outgoing edges with the *wrong* value `2`.
- Later pops `(5,2)` → discovers `5+(-10)=-5 < 2`!
  - If you lock popped nodes with `vis[]` (classic Dijkstra), `1` stays **wrong forever**.
  - Without `vis[]`, it re-pushes `1` and re-does all its work (can blow up to **exponential time**, and loops **forever** on a negative cycle!).

Rule of thumb:
- **All weights `>= 0`?** → Dijkstra (`O((V+E) log V)`).
- **Any negative weight?** → Bellman-Ford (or DAG topo relaxation if no cycles).
- **All weights equal (unweighted)?** → Plain BFS (`O(V+E)`).

## `priority_queue` vs `set`
- `priority_queue` (with `if(d>dist[it]) continue;`): shorter, faster in practice (lower constant factor), standard in CP.
- `set<pll>`: lets you actually erase `{old_dist, node}` before inserting `{new_dist, node}`. Slightly smaller heap size, slightly slower constant factor.

## Complexity
- **Time:** `O((V+E) log V)`
- **Space:** `O(V+E)` (for `dist` + `pq`)
