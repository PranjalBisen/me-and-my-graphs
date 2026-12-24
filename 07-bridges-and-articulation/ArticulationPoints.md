# Articulation Points (Cut Vertices)

## What Is Given (Problem Statement)
- An **undirected** graph with `n` nodes (`0..n-1`) and adjacency list `adj`.
- Goal: find all **articulation points** — **nodes** such that deleting the node (and all its edges) increases the number of connected components.

## Core Intuition (Just 3 Tiny Changes from Bridges!)
Compare deleting an **edge** vs deleting a **node**:
- **Bridges** (`low[v] > tin[u]`): you only delete edge `u -- v`. If `v` can still reach `u` through a cycle, `u` is still alive — **safe**!
- **Articulation Points** (`low[v] >= tin[u]`): you **delete `u` completely**!
  - Even if `v` had a back-edge straight to `u` (`low[v] == tin[u]`), **`u` is gone now** — so `v` is STILL trapped!
  - `v` can only survive if it reaches **strictly above `u`** (`low[v] < tin[u]`).

## The 3 Rules to Never Forget
1. **`low[it] >= tin[node]`** (for non-root nodes, `parent != -1`):
   - `>=` instead of strict `>`.
2. **Separate rule for the root (`parent == -1`):**
   - `tin[root]` is `0`, so **every** child has `low[it] >= 0` — the normal check would falsely mark every root!
   - Instead: the root is an articulation point **iff `children > 1`** (where `children` counts ONLY **unvisited** DFS tree calls, NOT total degree!).
   - *Sanity check:* in a triangle `0-1-2-0`, root `0` calls `dfs(1)`, which visits `2`. When `0` checks `2`, it's already visited → `children = 1` (not `2`) → root `0` is NOT a cut vertex!
3. **Use `isArt[node] = 1` (don't `push_back` inside the loop):**
   - A node with 3 disconnected child subtrees triggers the `if` 3 times — marking a boolean array stops duplicates!

## Exact Code Diff vs Bridges
Everything else (`tin`, `low`, `if(it==parent) continue;`, `min(...)`) is identical — literally just these lines change:
```cpp
// Bridges (is edge node--it a bridge?)
if(low[it]>tin[node]) bridges.push_back({node,it});

// Articulation Points (is node itself a cut vertex?)
if(low[it]>=tin[node]&&parent!=-1) isArt[node]=1;
// after loop:
if(parent==-1&&children>1) isArt[node]=1;
```

## Bridges vs Articulation Points Cheat Sheet
| | Bridges | Articulation Points |
|---|---|---|
| Removes | 1 **edge** | 1 **node** (and its edges) |
| Check | `low[v] > tin[u]` | `low[v] >= tin[u]` (if `parent != -1`) |
| Root rule | none needed | `children > 1` (unvisited DFS children) |
| Multi-edges? | need edge ID | don't matter! |

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V)`
