# Euler Tour (`tin`/`tout` Flattening)

## What Is Given (Problem Statement)
- A rooted tree (`n` nodes, `root`, undirected `adj`).
- Goal: flatten the tree into a normal 1D array so that **every subtree becomes a single contiguous subarray** `[L ... R]`.

## Core Intuition
Run a normal DFS and keep a stopwatch `timer = 0`:
- When you **enter** `node`: record `tin[node] = timer`, append `node` to `flat`, and do `timer++`.
- Visit all children (skipping `parent`).
- When you **leave** `node`: record `tout[node] = timer - 1`.

Because DFS finishes a node's **entire subtree** before leaving it, every descendant of `node` gets stamped between `tin[node]` and `tout[node]` — zero gaps!

## Tiny Dry Run
Tree: `0` has children `1, 2`; `1` has child `3`.
- Enter `0`: `tin[0]=0`, `flat=[0]`
- Enter `1`: `tin[1]=1`, `flat=[0, 1]`
- Enter `3`: `tin[3]=2`, `flat=[0, 1, 3]` → leave `3`: `tout[3]=2`
- Leave `1`: `tout[1]=2`
- Enter `2`: `tin[2]=3`, `flat=[0, 1, 3, 2]` → leave `2`: `tout[2]=3`
- Leave `0`: `tout[0]=3`

Check every subtree:
- Subtree of `0`: `flat[0..3]` = `{0, 1, 3, 2}` ✓
- Subtree of `1`: `flat[1..2]` = `{1, 3}` ✓
- Subtree of `2`: `flat[3..3]` = `{2}` ✓

## 3 Instant Superpowers (All `O(1)`!)
1. **Subtree range:** `flat[tin[u] ... tout[u]]` (drop a Segment Tree / Fenwick / Prefix Sum on `flat[]` for **subtree sum & update queries**!).
2. **Subtree size:** `tout[u] - tin[u] + 1`.
3. **Ancestor check (*"is `u` an ancestor of `v`?"*):** `tin[u] <= tin[v] && tout[v] <= tout[u]` *(notice: `v`'s time window sits completely inside `u`'s time window!)*.

*(Note: there's also a `2n` variant that pushes `+val` on entry and `-val` on exit — useful for root-to-node path sum queries with a Fenwick tree.)*

## Complexity
- **Time:** `O(n)`
- **Space:** `O(n)`
