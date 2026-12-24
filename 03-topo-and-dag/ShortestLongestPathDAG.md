# Shortest & Longest Path in a DAG

## Problem Statement
Given a **weighted Directed Acyclic Graph (DAG)** and a starting node `src`, find the **shortest** (minimum sum of weights) or **longest** (maximum sum of weights) path distance from `src` to every other node.

## Core Idea
Why does this become *ridiculously* simple on a DAG?
- In **topo order**, when you arrive at node `it`, **every** node that can possibly reach `it` has already been processed and relaxed!
- So `dist[it]` is **100% final** the moment you reach it — you only ever need **one single pass** over `topoSort`.

## Algorithm
1. Compute `topoSort` of the DAG (using DFS post-order or Kahn's).
2. Initialize:
   - **Shortest path:** `vll dist(n,INF); dist[src]=0;`
   - **Longest path:** `vll dist(n,-INF); dist[src]=0;`
3. For each `it` in `topoSort`:
   - Skip if unreachable (`dist[it]==INF` for shortest, `dist[it]==-INF` for longest).
   - For each edge `(node, wt)` from `it`:
     - **Shortest:** `if(dist[it]+wt<dist[node]) dist[node]=dist[it]+wt;`
     - **Longest:** `if(dist[it]+wt>dist[node]) dist[node]=dist[it]+wt;`

## Why This Beats Dijkstra / BFS Here
- **Negative edge weights:** Dijkstra breaks on negative weights; DAG relaxation handles them effortlessly (no cycles ⇒ no negative cycles!).
- **Faster:** `O(V+E)` instead of Dijkstra's `O((V+E) log V)`.
- **Longest path:** in a general graph with cycles, longest path is **NP-hard**. In a DAG, you just flip `INF -> -INF` and `< -> >` and it's still `O(V+E)`!

## Notes & Gotchas
- Always guard `if(dist[it]!=INF)` (or `!=-INF`) before adding `wt` — otherwise `LLONG_MAX+wt` overflows!
- Unreachable nodes stay `INF` (shortest) or `-INF` (longest).
- If a problem asks for the **longest path starting from ANY node** (no fixed `src`), just initialize every `dist[i]=0` instead of `-INF`.
- **Complexity:** Time `O(V+E)`, Space `O(V)`.
