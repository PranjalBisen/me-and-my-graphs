# Hierholzer's Algorithm (Directed Eulerian Path / Circuit)

## What Is Given (Problem Statement)
- A **directed** graph with `n` nodes (`0..n-1`) and adjacency list `adj`.
- Goal: find a walk that uses **every directed edge EXACTLY once**.
  - **Eulerian Circuit:** starts and ends at the same node.
  - **Eulerian Path:** starts and ends at different nodes.

## Existence Check (Degree Rules)
- **Circuit:** every node has `out[i] == in[i]`.
- **Path:** exactly **1** node has `out[i] - in[i] == 1` (forced `start`), **1** node has `in[i] - out[i] == 1` (forced `end`), and every other node has `out[i] == in[i]`.
- **Connectivity:** checking `path.size() == m + 1` at the end automatically verifies that all edges were reachable from `start`!

## Core Intuition (Why Post-Order Works Here!)
Think of walking greedily and deleting each edge with `pop_back()`:
- Suppose you walk straight from `start` to `end`, **skipping a side-loop** hanging off some middle node `M`.
- Because `M` is in the middle of your DFS call stack, when you hit `end` (no outgoing edges left), DFS pushes `end`, returns back to `M`, and sees **`M` still has an unused edge!**
- So DFS explores the **entire side-loop** from `M -> ... -> M` first, pushing it right before `M`!
- When you **reverse `path`** at the end, the loop sits cleanly right in the middle: `start -> ... -> M -> (loop) -> M -> ... -> end`!

## Why No `vis[]` Array?
Because you're allowed to **revisit nodes** — you're only forbidden from **reusing edges**, and `adj[node].pop_back()` literally deletes each edge in `O(1)`!

## Useful Tricks
- **Lexicographically smallest path** (e.g. LeetCode 332 *Reconstruct Itinerary*): sort each `adj[u]` in **descending** order so `back()` always picks the smallest neighbor first.
- **Huge `E` (`>= 1e5`):** swap the 7-line recursive `dfs` for an explicit `stack<int>` to avoid stack overflow.

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V+E)`
