# A\* Search Algorithm

## What Is Given (Problem Statement)
- A **2D grid** (`1` = open cell, `0` = blocked wall/obstacle) — *(or any weighted graph with `wt>=0`)*.
- A starting cell `src` and a **target cell `dest`**.
- Goal: reach `dest` from `src` with the **shortest path**, exploring as few cells as possible.

## Core Intuition (Dijkstra + "Brains")
- **Dijkstra** is blind: it only tracks `g` (how far you've walked from `src`), so it spreads out in all directions equally.
- **A\*** adds a smart guess `h` (how far is *left* to reach `dest`), so it prioritizes cells that are **close to `src` AND look close to `dest`**.

## The Formula: `f = g + h`
- **`g`** = exact cost paid so far (`src -> current cell`) — stored in `dist[row][col]`.
- **`h`** = guessed remaining cost (`current cell -> dest`) — computed using a heuristic.
- **`f = g + h`** = estimated **total trip cost** through this cell.

## Open List & Closed List (How GFG Names It)
- **Open List** = our `pq` (min-heap storing `{f, {row, col}}`) — all discovered candidate cells waiting to be explored.
- **Closed List / best `g`** = `dist[row][col]` + the stale check `if(f>dist[row][col]+calcH(...)) continue;`.

## What If the Smallest-`f` Path Is Blocked / Hits a Dead End?
**`f` is just a priority order, NOT a permanent commitment!**
- Suppose you pick the cell with smallest `f` and walk into a wall / dead end.
- That cell is popped from `pq` and pushes **no** valid neighbors.
- All the **other** candidate cells discovered earlier are **still sitting inside `pq`**.
- On the very next loop iteration, `pq` automatically pops the **next smallest `f`** left in the queue and explores around the wall!
- Only if `pq` becomes completely **empty** do we know there is truly no path to `dest` (return `-1`).

## How to Calculate `h` (3 Heuristics)
1. **Manhattan Distance** — **4 directions** (up, down, left, right):
   - `h = abs(r - dest.F) + abs(c - dest.S)`
2. **Diagonal (Octile) Distance** — **8 directions** (like a chess king):
   - `dr = abs(r - dest.F)`, `dc = abs(c - dest.S)`
   - `h = D*(dr+dc) + (D2 - 2*D)*min(dr,dc)` (`D=1`, `D2=sqrt(2)`)
3. **Euclidean Distance** — **any direction** (straight-line distance):
   - `h = sqrt((r - dest.F)^2 + (c - dest.S)^2)`

> **Golden rule:** `h` must **never overestimate** the true remaining distance (admissible).  
> Set `h = 0` everywhere → A\* literally **becomes Dijkstra**!  
> **If the destination is unknown** (or you want distances to *all* nodes), you can't compute a useful `h`, so A\* gives no speedup over Dijkstra — it's only faster when you know **where** you're trying to reach.

## When to Use What
- **1 source → 1 destination:** A\*
- **1 source → all destinations:** BFS (unweighted) / Dijkstra (weights `>=0`) / Bellman-Ford (negative weights)
- **All pairs:** Floyd-Warshall

## Notes & Complexity
- Check `row==dest.F && col==dest.S` **when popping** from `pq` (not when pushing a neighbor) — guarantees optimal distance even with diagonal/weighted edges.
- **Worst-case Time:** `O((V+E) log V)` (usually way faster in practice when `h` guides well).
- **Space:** `O(V)`.
