# Kahn's Algorithm (BFS Topo Sort)

## Problem Statement
Given a **Directed Acyclic Graph (DAG)** with `V` vertices and `E` edges, return a linear order of vertices such that for every directed edge `u -> v`, vertex `u` comes before `v`.

## Core Idea
Think of prerequisites (like college courses):
- You can only take a course when **all** of its prerequisites are done (`indegree==0`).
- Once you take it, cross it off — every course that depended on it now has one fewer prerequisite left (`indegree[node]--`).
- Whenever a course drops to `indegree==0`, it's unlocked and ready to join the queue.

## Algorithm
1. Compute `indegree` of every vertex (number of incoming edges).
2. Push **all** vertices with `indegree==0` into the queue `q` first.
3. Run `while(q.size())`:
   - Pop `it`, push it to `topoSort`.
   - For each neighbor `node` of `it`: `indegree[node]--`; if `indegree[node]==0`, push `node`.

## Gotchas & Bonus
- **Don't** put `while(q.size())` inside the initial `for` loop — push all starting `indegree==0` nodes first, *then* run the `while` loop once (otherwise nodes unlocked mid-way get pushed twice).
- **Free cycle detection:** if `topoSort.size()!=n` at the end, the directed graph has a **cycle** (not a DAG), because nodes inside a cycle never hit `indegree==0`.
- **Complexity:** Time `O(V+E)`, Space `O(V)`.
