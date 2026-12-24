# Bellman-Ford Algorithm

## What Is Given (Problem Statement)
- `n` nodes (`0..n-1`).
- A list of directed edges `{u, v, wt}` where **`wt` can be negative** (for undirected graphs, add both `u->v` and `v->u`).
- A source node `src`.
- Goal: find the shortest distance from `src` to every node — **OR** report that a **negative weight cycle** exists (making shortest distance `-∞`).

## Core Intuition
Unlike Dijkstra, Bellman-Ford doesn't try to be clever or greedy with a `pq`. It says:
> *"Just try relaxing **every single edge**, over and over, `n-1` times."*

### Why `n-1` Times? (Not `n`, Not `E`!)
- A simple path (no repeated nodes) with `n` nodes has at most **`n-1` edges**.
- After **pass 1**: all shortest paths using **1 edge** are guaranteed right.
- After **pass 2**: all shortest paths using **2 edges** are guaranteed right.
- ...
- After **pass `n-1`**: all shortest paths using **`n-1` edges** (i.e. **every** simple path!) are guaranteed right — no matter what order the edges are listed in!

*(Worst case example: a chain `0->1->2->3`, but edges are listed backwards `2->3, 1->2, 0->1`. Each pass only pushes `dist` one step forward, so it takes exactly `3 = n-1` passes!)*

## Why the `n`-th Pass Detects a Negative Cycle
If there is **no** negative cycle, every node already has its true shortest distance after `n-1` passes — nothing can possibly shrink anymore.  
So if **even one edge** still shrinks a distance on pass `n`, the path used `>= n` edges — which by pigeonhole principle **must repeat a node**, and since it got cheaper, that loop has a **negative total weight**!

## Important Gotchas
- **Always check `dist[u]!=INF`** before doing `dist[u]+wt<dist[v]` (prevents `LLONG_MAX+wt` overflow).
- **Reachable vs entire graph:** with `dist[u]!=INF`, pass `n` only catches negative cycles **reachable from `src`**. To check if *any* negative cycle exists anywhere in a disconnected graph, start with `dist[i]=0` for all nodes.
- **Undirected negative edge:** a single undirected edge with `wt<0` is immediately a negative cycle (`u -> v -> u` costs `2*wt < 0`).
- **Early exit:** if a full pass updates nothing (`!updated`), you can `break` early (already converged!).
- **Sentinel note:** be careful returning `{-1}` on a negative cycle in problems where `-1` could be a valid negative distance (use a `bool` flag or return empty `{}` instead).

## Dijkstra vs Bellman-Ford
- **All `wt >= 0`?** → Dijkstra (`O((V+E) log V)` — way faster).
- **Negative weights / need negative-cycle check?** → Bellman-Ford (`O(V*E)`).
- **Negative weights AND it's a DAG (no cycles)?** → Topo order relaxation (`O(V+E)`).

## Complexity
- **Time:** `O(V*E)`
- **Space:** `O(V)`
