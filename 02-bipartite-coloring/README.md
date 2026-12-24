# Bipartite Coloring (2-Coloring)

## Core Idea
Try to color every node with either `0` or `1` (unvisited = `-1`) so that **no edge connects two nodes of the same color**.  
If you can do that for the whole graph, it's **bipartite**. If you ever hit a neighbor that already has your color, it's **not bipartite**.

Because `color` starts at `-1`, it doubles as your `vis` array — no need for a separate `vis`.

## Flipping the Color
- For a **starting node** of a new component: always give it `0`.
- For a **neighbor** of `node`: give it `1-color[node]` (or `!color[node]`).
  - `1-0 = 1`
  - `1-1 = 0`
  - Watch out: never do `1-color[i]` when `color[i]==-1`, because `1-(-1) = 2`!

## Things Worth Remembering

### 1. Disconnected Graphs
A graph might have multiple separate components, and one of them could fail even if the first component looks fine. Always wrap BFS/DFS in a loop over every node and kick off a new traversal whenever `color[i]==-1`.

### 2. Self-Loops (`u -> u`)
A node connected to itself can never have a "different color from itself." You don't need any special `if` for this — when looping over `adj[node]`, `it` will be `node`, so `color[it]==color[node]` triggers right away and returns not bipartite. (A self-loop is just an odd cycle of length 1.)

### 3. Odd Cycle Detection
**Theorem:** A graph is bipartite **iff** it has no odd-length cycle.
- **Even cycle (e.g. length 4):** `0 -> 1 -> 0 -> 1 -> 0` — closes back cleanly on the starting color.
- **Odd cycle (e.g. triangle, length 3):** `0 -> 1 -> 0 -> 0` — the last edge collides with the start node's color.

So whenever a problem asks *"does this undirected graph contain an odd cycle?"*, it's literally the exact same bipartite template.

### 4. 1-Indexed Graphs
Many CP problems (like CSES *Building Teams*) number nodes `1..n` instead of `0..n-1`. Just allocate `vi color(n+1,-1)` and loop `for(int i=1;i<=n;i++)`.

### 5. 2-Group Splitting
If a problem asks you to actually split nodes into two groups/teams (not just print YES/NO), you already have the answer when the traversal finishes — `color[i]` holds each node's team (`0` or `1`, or `color[i]+1` if they want `1`/`2`).

### 6. 4-Directional Grids Are Always Bipartite
On a normal grid where you only move up/down/left/right, you can always chessboard-color it using `(row+col)%2`. Every step flips the parity of `row+col` (odd ↔ even), so two adjacent cells can never match. You only need to actually run bipartite coloring when there are non-standard edges (diagonals, jumps, custom constraints, etc.).

## BFS vs DFS Here
Both do the exact same job and run in `O(V+E)`:
- **BFS** flips color level-by-level (nice when you also want distances, or when deep recursion could stack-overflow).
- **DFS** flips color down each recursive branch (super short to write).


## What if instead of 2 they ask for M colors? (The `(color+1)%M` trap!)
It's super tempting to think *"just do `(color[node]+1)%M` instead of `1-color[node]`"* — **that actually breaks for `M>=3`!**

### Why it breaks
- With **2 colors**, a node's color is **forced**: if `node` is `0`, its neighbor *must* be `1`. Zero guessing, so simple BFS/DFS is exact (`O(V+E)`).
- With **3+ colors**, each neighbor has multiple choices, and blindly doing `(color[node]+1)%M` causes false conflicts:
  - Example with `M=3`: triangle `A-B-C` (`A` connects to both `B` and `C`, and `B` connects to `C`).
  - Starting at `A=0`: both `B` and `C` are neighbors of `A`, so both get `(0+1)%3 = 1` → **conflict on `B-C`**!
  - Even though `A=0, B=1, C=2` is obviously valid.

### What actually works for `M>=3`
- **Decision problem (*"can this graph be M-colored?"*):** You need **backtracking**, not simple BFS/DFS. For each node, try colors `0..M-1` that aren't used by any already-colored neighbor; if a branch fails, reset `color[node]=-1` and try the next color. (In general this is NP-complete — `O(M^V)` worst case.)
- **Greedy neighbor check (when you have plenty of colors, e.g. `max_degree+1`):** Instead of `(color[node]+1)%M`, check the colors of all **already-colored neighbors** of `node` and pick the smallest color not used by them. Still doesn't guarantee the *minimum* number of colors, though.
