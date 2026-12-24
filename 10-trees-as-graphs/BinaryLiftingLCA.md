# Binary Lifting (K-th Ancestor & LCA)

## What Is Given (Problem Statement)
- A rooted tree with `n` nodes (`0..n-1`), `root`, and adjacency list `adj`.
- **Up to `Q = 2*10^5` queries** of:
  1. **K-th ancestor of `u`:** who is `k` steps above `u`?
  2. **LCA(`u, v`) (Lowest Common Ancestor):** what is the **deepest** node that is an ancestor of **both** `u` and `v`?

*(Naive way: walk up `parent[u]` one step at a time → `O(n)` per query → `O(n*Q)` TLE!)*

---

## Core Intuition (Powers-of-2 Super-Jumps!)
Any number `k` can be written as a sum of **powers of 2** (its binary bits!).
- Want to jump **`13` steps** up?
  - `13 = 8 + 4 + 1` (`1101` in binary).
  - Instead of **13** tiny steps of `1`, you take **3 big jumps**: jump `8`, jump `4`, jump `1`!

So we precompute a table **`up[node][k]`** = *"the `2^k`-th ancestor of `node`"* (`-1` if it goes past the root):
- `up[node][0]` = parent (`1` step up)
- `up[node][1]` = grandparent (`2` steps up)
- `up[node][2]` = `4` steps up
- `up[node][3]` = `8` steps up
- ... up to `LOG` (`~20` covers `n <= 10^6`!).

### How to Fill `up[node][k]` (One Line!)
To jump `2^k` steps up:
> Jump **`2^(k-1)`** steps up, then from where you land, jump **`2^(k-1)`** steps up again!
> (e.g. `8 = 4 + 4`, `4 = 2 + 2`, `2 = 1 + 1`)

```cpp
if(up[node][k-1]==-1) up[node][k]=-1;
else up[node][k]=up[up[node][k-1]][k-1];
```

Because DFS visits `parent` **before** `node`, `up[parent][...]` is already filled when we compute `up[node][...]`!

---

## How `getLCA(u, v)` Works (4 Steps!)
1. **Make `u` the deeper node:** `if(depth[u]<depth[v]) swap(u,v);`
2. **Level them up:** lift `u` up by `depth[u] - depth[v]` steps. Now both `u` and `v` sit on the **exact same level**!
3. **Check if they met:** `if(u==v) return u;` *(happens when `v` was already directly above `u`!)*.
4. **Jump BOTH up together (BIG jumps first: `i = LOG-1` down to `0`):**
   - If `up[u][i] != up[v][i]`, they **haven't** collided at/above the LCA yet — take the jump for both!
   - If `up[u][i] == up[v][i]`, that jump landed **at or above** the LCA — **skip it** (we'd overshoot!).
   - After trying all powers of 2 down to `1`, both `u` and `v` sit **literally 1 step BELOW the LCA**!
   - Return **`up[u][0]`**!

## Why Loop `i` from `LOG-1` Down to `0` (Big → Small)?
Just like greedy binary representation! Suppose the true distance from `u` to the LCA is **`6`**, so we want to jump **`5`** steps (stop 1 step below at distance 1):
- `i=3` (jump 8): lands above LCA (`up[u][3] == up[v][3]`) → **skip**.
- `i=2` (jump 4): still different (`up[u][2] != up[v][2]`) → **jump 4!** (gap left = 2)
- `i=1` (jump 2): lands ON the LCA (`up[u][1] == up[v][1]`) → **skip**.
- `i=0` (jump 1): still different (`up[u][0] != up[v][0]`) → **jump 1!** (gap left = 1)
- Done! Both sit 1 step below LCA → return `up[u][0]`!

## Tiny Visual Trace
```
        0          (depth 0)
       / \
      1   2        (depth 1)
     / \
    3   4          (depth 2)
   /
  5                (depth 3)
```
Find `LCA(5, 4)`:
1. `depth[5]=3`, `depth[4]=2` → already `u=5, v=4`.
2. Lift `5` by `3-2 = 1` step → `u = up[5][0] = 3`! Now `u=3, v=4` (both depth `2`).
3. `u != v` (`3 != 4`).
4. Try big jumps:
   - `up[3][1] = 0 == up[4][1] = 0` → skip!
   - `up[3][0] = 1 == up[4][0] = 1` → skip!
5. Return `up[3][0]` = **`1`**! Exact LCA!

## Free Bonus
- **Distance between `u` and `v` in a tree:**
  `depth[u] + depth[v] - 2 * depth[getLCA(u, v, ...)]` — in **`O(log n)`**!
- Works for **weighted** trees too (just maintain `distFromRoot[]` instead of `depth[]` for the distance formula — `depth[]` is still used for leveling in `getLCA`).

## Complexity
- **Precompute (`buildBinaryLifting`):** `O(n log n)` time, `O(n log n)` space.
- **Each `lift` / `getLCA` query:** `O(log n)` time.
