# Tarjan's Bridges (Critical Connections)

## What Is Given (Problem Statement)
- An **undirected** graph with `n` nodes (`0..n-1`) and adjacency list `adj`.
- Goal: find all **bridges** — edges `(u, v)` such that **deleting that single edge** splits a component into two (increases the number of connected components).

## Core Intuition (Even Simpler Than Tarjan SCC!)
Imagine cutting edge `u -- v` (where DFS walked from `u` down into `v`):
> *"After I cut `u -- v`, does `v` (or anyone in `v`'s subtree) have a **secret back-door** reaching `u` or an ancestor above `u`?"*

- **YES (`low[v] <= tin[u]`):** there's another route back to `u` (or above `u`). So `u -- v` is part of a cycle — **NOT a bridge!**
- **NO (`low[v] > tin[u]`):** the edge `u -- v` is the **only** wire connecting `v`'s whole subtree to `u` and the rest of the graph — **BRIDGE!**

## Difference vs Tarjan's SCC
| | Tarjan SCC | Tarjan Bridges |
|---|---|---|
| Graph type | **Directed** | **Undirected** |
| Needs `onStack`? | YES | **NO** (no one-way cross-edges!) |
| Needs `if(it==parent) continue;`? | NO | **YES** (don't walk straight back on the edge you came from!) |
| Condition | `low[u] == tin[u]` | **`low[v] > tin[u]`** (strict `>`!) |

## Why `low[v] > tin[u]` (and NOT `>=`)?
Think about a triangle `0 - 1 - 2 - 0`:
- `0` (`tin=0`) → `1` (`tin=1`) → `2` (`tin=2`).
- `2` sees `0` (`tin=0`) → `low[2] = 0`.
- Coming back to `1`: `low[1] = 0`. Is `low[2](0) > tin[1](1)`? **NO** (`0 <= 1`).
- Now suppose instead `0` is connected to triangle `1 - 2 - 3 - 1` via edge `0 - 1`:
  - `0` (`tin=0`) → `1` (`tin=1`) → `2` (`tin=2`) → `3` (`tin=3`) → back-edge to `1` (`tin=1`)!
  - So `low[2] = 1 == tin[1]`.
  - Is edge `1 - 2` a bridge? **NO** — `2` can still reach `1` via `2 - 3 - 1`!
  - Is edge `0 - 1` a bridge? Check `low[1](1) > tin[0](0)` → **YES!** `1`'s whole triangle falls off if you cut `0 - 1`!

## Exact Code Diff vs Articulation Points
Everything else (`tin`, `low`, `if(it==parent) continue;`, `min(...)`) is identical — literally just these lines change:
```cpp
// Bridges (is edge node--it a bridge?)
if(low[it]>tin[node]) bridges.push_back({node,it});

// Articulation Points (is node itself a cut vertex?)
if(low[it]>=tin[node]&&parent!=-1) isArt[node]=1;
// after loop:
if(parent==-1&&children>1) isArt[node]=1;
```

## Robbins' Theorem (The Kosaraju Connection!)
- Just flipping an undirected graph directly does **nothing** (every edge is already `u <-> v`).
- **Robbins' Theorem:** an undirected connected graph can be oriented into a **strongly connected** directed graph (1 giant SCC) **iff** it has **no bridges**.
- If you orient every edge along DFS (tree edges `parent -> child`, back-edges `descendant -> ancestor`) and **then** run Kosaraju:
  - Every cycle becomes a directed cycle (stays inside 1 SCC).
  - Every **bridge** stays strictly one-way, so Kosaraju splits its two ends into **different SCCs**!
- Why CP still uses Tarjan: orienting edges already needs a DFS, and adding `if(low[it]>tin[node])` inside that **same 1 DFS** is just 2 lines (no `revAdj`, no second pass).

## Gotchas
- **Parallel edges (multi-edges):** if there are two edges between `u` and `v`, neither is a bridge! Skipping by `it == parent` would skip *both* — so pass an **edge ID** instead and skip `edgeId == parentEdgeId`.
- **Disconnected graphs:** wrap in `for(int i=0;i<n;i++) if(tin[i]==-1) dfs(i,-1,...)`.

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V)`
