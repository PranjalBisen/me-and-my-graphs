# Welsh-Powell (Greedy Coloring)

## The Problem Statement
You're given an undirected graph. Assign a color to every node such that:
1. **No two connected nodes share the same color.**
2. Try to use as **few colors as possible**.

**Real-world picture (exam scheduling):**
- Each node = an exam.
- An edge between two exams = at least one student takes both (they can't happen together).
- Each color = a time slot.
- Goal: schedule all exams with zero clashes in as few time slots as possible.

## Core Idea & Intuition
Not all nodes are equally annoying to place:
- A node with **10 neighbors** (high degree) is super constrained — lots of conflicts.
- A node with **1 neighbor** (low degree) can easily fit into leftover colors later.

So color the **most constrained nodes first** (highest degree first). If you color easy low-degree nodes first, they might steal colors that a hub node really needs later. Then finish **one entire color at a time** — pack as many non-conflicting nodes as possible into `col=0`, then whatever's left gets packed into `col=1`, and so on.

## Algorithm
1. Sort all nodes by **degree descending**.
2. Start with `col=0`.
3. While there's an uncolored node left:
   - Take the first uncolored node in sorted order and give it `col`.
   - Walk down the rest of the sorted list: if a node is uncolored and **has no neighbor already colored `col`**, give it `col` too.
   - Do `col++`.

> Small note on the inner check: checking `color[it]==col` works right inside the same pass because every node assigned `col` so far is guaranteed not to be adjacent to any other node assigned `col`.

## When to Use What (Big Picture)
- **Is it 2-colorable (bipartite)?** → BFS/DFS with `1-color[node]` (`O(V+E)`, **exact**).
- **Color any graph fast with "few" colors?** → Welsh-Powell (fast heuristic, uses at most `max_degree+1` colors, **NOT guaranteed minimum** — it can even fail to find 2 colors on certain bipartite graphs!).
- **Exact answer for "can we color with M colors?" (`M>=3`)?** → Backtracking (`O(M^V)`, NP-complete).

## Notes
- If a problem asks for the actual colors (not just the count), pass `vi &color` by ref or return it.
- Assumes no self-loops (standard for graph coloring).
- Time complexity: `O(V log V + V*(V+E))` worst case (each color pass scans up to `V` nodes and `2E` edges).
