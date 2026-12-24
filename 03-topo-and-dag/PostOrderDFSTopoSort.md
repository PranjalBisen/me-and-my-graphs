# Post-Order DFS Topo Sort

## Problem Statement
**Same problem as Kahn's:** given a **Directed Acyclic Graph (DAG)**, put all vertices in a line so that for every directed edge `u -> v`, `u` appears **before** `v`.

**Real-world picture (tasks with dependencies):**
- Edge `u -> v` means: *"do `u` before you do `v`"* (e.g. `socks -> shoes`, `shirt -> jacket`).
- You want one valid order to finish all tasks without breaking any rule.

## Core Idea (Why It's Backwards First!)
Think of DFS as asking: *"Before I mark task `u` as done, let me finish every task that comes AFTER `u`."*

- `dfs(u)` explores all outgoing neighbors `v` first.
- Once **every** task that depends on `u` is finished and pushed into `topoSort`, **only then** we push `u`.
- That guarantees: in the raw `topoSort`, **every `v` sits before `u`** (exact reverse of what we want!).
- So we call `reverse(all(topoSort))` at the end — now **every `u` sits before `v`**.

## Tiny Dry Run
Edges: `A -> C`, `B -> C`, `C -> D`
Suppose loop runs `B`, then `A`, then `C`, then `D`:
1. Start `dfs(B)`:
   - `B` goes to `C` → `C` goes to `D`.
   - `D` has no outgoing edges → **push `D`** (`[D]`).
   - `C` is done → **push `C`** (`[D, C]`).
   - `B` is done → **push `B`** (`[D, C, B]`).
2. Loop picks `A` (unvisited):
   - `A` sees `C` already visited → skips it.
   - `A` is done → **push `A`** (`[D, C, B, A]`).
3. **Reverse it:** `[A, B, C, D]`.
   - Check every edge: `A->C` (✓), `B->C` (✓), `C->D` (✓)!

## Why ONLY Post-Order (and NOT Pre-Order)?
If you pushed `node` on entry (**pre-order**) in the exact same dry run starting at `B`:
- Enter `B` → push `B` (`[B]`)
- Enter `C` → push `C` (`[B, C]`)
- Enter `D` → push `D` (`[B, C, D]`)
- Enter `A` → push `A` (`[B, C, D, A]`)

Result: `[B, C, D, A]` → **WRONG!** `C` came before `A` even though `A -> C`!  
Post-order avoids this because `C` is guaranteed to finish before *both* `B` and `A` finish.

## Notes
- **Cycle detection:** unlike Kahn's, plain `vis[]` DFS does **not** detect cycles in directed graphs — you need a separate `pathVis[]` (3-state) array for that.
- **Complexity:** Time `O(V+E)`, Space `O(V)`.
