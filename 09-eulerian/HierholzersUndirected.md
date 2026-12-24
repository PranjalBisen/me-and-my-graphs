# Hierholzer's Algorithm (Undirected Eulerian Path / Circuit)

## What Is Given (Problem Statement)
- An **undirected** graph with `n` nodes (`0..n-1`) and `m` edges `{u, v}`.
- Goal: walk through **every undirected edge EXACTLY once** (draw the shape without lifting your pen or retracing a line!).

## Existence Check (Degree Rules)
- **Eulerian Circuit (same start & end):** **0** nodes have odd degree.
- **Eulerian Path (different start & end):** **exactly 2** nodes have odd degree (those 2 nodes are your forced `start` and `end`).
- Any other count of odd-degree nodes → **impossible**!
- *(Checking `path.size() == m + 1` at the end automatically verifies all edges were in 1 connected component!)*

## The ONLY Difference vs Directed Hierholzer's
In a directed graph, popping `adj[u].pop_back()` deletes the edge completely.  
In an **undirected** graph, the edge `(u, v)` sits in **both** `adj[u]` AND `adj[v]`!
- **Fix:** give each edge a unique `id` (`0..m-1`), push `{v, id}` to `adj[u]` and `{u, id}` to `adj[v]`, and keep `vi used(m,0)`.
- When popping an edge, if `used[id]` is already `1` → skip it! Otherwise set `used[id]=1` and recurse.
- **Bonus:** handles **parallel edges** AND **self-loops** cleanly with zero extra code!

## Directed vs Undirected Cheat Sheet
| | Directed | Undirected |
|---|---|---|
| Circuit rule | all `out[i] == in[i]` | `0` odd-degree nodes |
| Path rule | one `out-in==1`, one `in-out==1` | `2` odd-degree nodes |
| Delete edge | just `adj[node].pop_back()` | `pop_back()` + `used[edgeId]=1` |
| Final check | `path.size() == m + 1`, reverse | `path.size() == m + 1`, reverse |

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V+E)`
