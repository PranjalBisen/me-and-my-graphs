# Floyd-Warshall Algorithm

## What Is Given (Problem Statement)
- `n` nodes (`0..n-1`).
- An `n × n` matrix `dist[i][j]`:
  - `dist[i][i] = 0`
  - `dist[u][v] = wt` if edge `u -> v` exists *(take `min` if there are parallel/multiple edges!)*
  - `dist[i][j] = INF` if no direct edge exists.
- Goal: find the **shortest path between EVERY pair of nodes `(i, j)`** (all-pairs shortest path).

## Core Intuition
Just ask one simple question over and over:
> *"For every pair `(i, j)`, is taking a detour **via node `k`** cheaper than going the best way I know so far?"*

`dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`

You unlock intermediate pit-stops **one by one**:
- After `k=0`: best paths allowed to pass through `{0}`.
- After `k=1`: best paths allowed to pass through `{0, 1}`.
- ...
- After `k=n-1`: best paths allowed to pass through `{0, 1, ..., n-1}` (all nodes!).

## Why `k` MUST Be the Outermost Loop
- If you put `k` on the inside, when computing `dist[i][j]` through `k`, `dist[i][k]` and `dist[k][j]` might not have unlocked earlier pit-stops yet — so you miss multi-hop detours!
- With `k` on the **outside**, every `i->k` and `k->j` already includes all pit-stops `{0..k-1}`, so combining them works cleanly as DP.

## Negative Cycle Detection
At the end, check the diagonal:
- Normally `dist[i][i] == 0` (staying put costs 0).
- If **any `dist[i][i] < 0`**, that means node `i` can walk in a loop back to itself for a negative total cost → **negative weight cycle exists!**

## Gotchas
- **Always guard `dist[i][k]!=INF && dist[k][j]!=INF`** before adding — prevents `LLONG_MAX + wt` overflow.
- **Parallel edges:** when reading input edges `(u, v, wt)`, do `dist[u][v]=min(dist[u][v], wt)` (don't blindly overwrite!).
- **Constraints hint:** in CP, whenever `n <= 400-500` and they ask lots of `(u, v)` shortest-path queries, think Floyd-Warshall!

## Complete Cheat Sheet (`04-shortest-paths`)
- **Unweighted (all `wt=1`)** → BFS `O(V+E)`
- **1 source → 1 known target (`wt>=0`)** → A\*
- **1 source → all (`wt>=0`)** → Dijkstra `O((V+E) log V)`
- **1 source → all (negative weights / cycle check)** → Bellman-Ford `O(V*E)`
- **Weighted DAG (even negative weights)** → Topo order relaxation `O(V+E)`
- **All pairs `(i, j)`** → Floyd-Warshall `O(V^3)`

## Complexity
- **Time:** `O(V^3)`
- **Space:** `O(V^2)`
