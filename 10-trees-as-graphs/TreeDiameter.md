# Tree Diameter (2-BFS & DP)

## What Is Given (Problem Statement)
- An undirected **tree** with `n` nodes (`0..n-1`) and adjacency list `adj`.
- Goal: find the **diameter** — the length of the **longest path between ANY two nodes** in the tree.

---

## Method 1: 2-BFS Trick
1. Run BFS from **any** node (say `0`) and grab the farthest node **`A`**.
2. Run BFS from **`A`** — the distance to its farthest node **`B`** IS the diameter!

### What if multiple nodes tie for farthest in BFS 1?
**Pick ANY one of them — it still works 100% of the time!**
- Example: a star graph (`0` connected to `1, 2, 3, 4`). All 4 leaves tie at distance `1` from `0`. Pick literally any leaf (say `2`), run BFS from `2` → farthest distance is **`2`**, the exact diameter!
- Why? In a tree (with weights `>= 0`), **every** node that maximizes distance from an arbitrary node `s` is guaranteed to be an endpoint of *some* true diameter.

> **Bonus:** 2-BFS also hands you the **two actual endpoints `(A, B)`** (super handy when a problem asks for the farthest distance from *every* node — just run one more BFS from `B`!).

> **Gotcha:** 2-BFS only works when edge weights are **`>= 0`**.

---

## Method 2: Tree DP (1 DFS!)
Every path in a tree has **one highest turning-point node**.
- For each node, ask every child: *"what's the deepest chain going down through you?"*
- Keep the **top 2** depths (`best1`, `best2`).
- Longest path passing through `node` = **`best1 + best2`**.
- Return **`best1`** up to `node`'s parent.

> **Advantage:** works in **1 DFS** AND handles **negative edge weights** (just initialize `best1=0, best2=0` so you're allowed to drop negative branches!).

## 2-BFS vs DP
- **Need endpoints `(A, B)` or non-negative weights?** → 2-BFS (also iterative, zero stack-overflow risk!).
- **Negative weights or already doing a DFS?** → DP.

## Complexity
- **Time:** `O(n)`
- **Space:** `O(n)`
