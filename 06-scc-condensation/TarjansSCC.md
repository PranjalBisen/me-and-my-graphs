# Tarjan's Algorithm (SCC)

## Same Problem as Kosaraju, One Fewer Pass
Find all SCCs in a **directed graph** — but in **ONE single DFS** (no need to reverse edges or build `revAdj`!).

## The 3 Things You Track (Plain English!)
1. **`tin[node]`** (birth time / timestamp):
   - When did DFS **first arrive** at `node`? (`0, 1, 2, ...`)
   - `-1` means unvisited (doubles as `vis[]`!).
2. **`low[node]`** (oldest ancestor I can loop back to):
   - What's the **smallest `tin`** reachable from `node` (while staying on the active stack)?
   - Starts equal to `tin[node]`.
3. **`st` + `onStack[node]`**:
   - A stack holding nodes currently being explored (not yet assigned to any SCC).
   - `onStack[it] == 1` means *"node `it` is still alive in the current active search — NOT already popped into an older SCC."*

## Core Intuition (Watch the Cycle Pull `low` Down!)
Imagine walking along DFS and dropping nodes onto a stack `st`:
- If you hit an already-visited node **`it` that is still `onStack`**, you found a **back-edge / cycle**!
  - Pull `low[node]` down to `min(low[node], tin[it])`.
  - As DFS returns back up the chain, every node copies `low[node] = min(low[node], low[it])` — so the **whole cycle gets pulled down** to that ancestor's `tin`!
- If after checking all neighbors, **`low[node] == tin[node]`**:
  - Nobody inside `node`'s subtree could loop back to anyone **older** than `node`.
  - That means **`node` is the head (top) of its SCC**!
  - Pop from `st` until you pop `node` itself (setting `onStack[x]=0`) — **that exact popped chunk is ONE SCC!**

## Why `onStack[it]` Is CRITICAL
Suppose `SCC1` (`{0,1}`) finished and got popped (`onStack=0`).  
Later, DFS explores a new node `2` that has a one-way edge **`2 -> 0`**.
- `0` IS visited (`tin[0] != -1`), **but `onStack[0] == 0`** (it already belongs to a dead/finished SCC!).
- Without `else if(onStack[it])`, `2` would shrink its `low[2]` down to `tin[0]` and falsely think it's in a cycle with `0`!
- With `onStack[it]`, we ignore `0` completely.

## Tiny Dry Run
`0 -> 1`, `1 -> 0`, `1 -> 2`, `2 -> 3`, `3 -> 2`
- Visit `0`: `tin=0, low=0`, `st=[0]`
- Visit `1`: `tin=1, low=1`, `st=[0,1]`
  - Sees `0` (`onStack=1`!) → **`low[1] = min(1, 0) = 0`**
  - Visit `2`: `tin=2, low=2`, `st=[0,1,2]`
    - Visit `3`: `tin=3, low=3`, `st=[0,1,2,3]`
      - Sees `2` (`onStack=1`!) → **`low[3] = min(3, 2) = 2`**
      - `low[3](2) != tin[3](3)` → wait, don't pop yet!
    - Back at `2`: `low[2] = min(2, 2) = 2`.
    - **`low[2] == tin[2]` (both `2`)!** Pop until `2`: pops **`{3, 2}`** (`onStack=0`)!
  - Back at `1`: `low[1] = min(0, 2) = 0`. `low[1](0) != tin[1](1)` → wait!
- Back at `0`: `low[0] = min(0, 0) = 0`.
  - **`low[0] == tin[0]` (both `0`)!** Pop until `0`: pops **`{1, 0}`**!

Result: `[ {3, 2}, {1, 0} ]` *(notice: **reverse** order of Kosaraju!)*

## Kosaraju vs Tarjan
- **Kosaraju:** 2 DFS passes + `revAdj`, easier to visualize/remember, outputs SCCs in **topo order**.
- **Tarjan:** 1 DFS pass, no `revAdj` (saves memory/time factor), outputs SCCs in **reverse topo order**.

## Complexity
- **Time:** `O(V+E)`
- **Space:** `O(V)`
