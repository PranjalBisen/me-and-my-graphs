# Condensation DAG

## What Is Condensation? (One Sentence)
> **Squash every SCC into ONE single super-node.**

Look what happens to a directed graph full of cycles:
```
Before:   (0 ⇄ 1 ⇄ 2)  --->  (3 ⇄ 4)  --->  (5)
             SCC 0            SCC 1        SCC 2

After:         [0]     --->    [1]    --->  [2]
```
The messy cycles vanish completely — what's left is **ALWAYS a DAG**!

## Why Is It Guaranteed to Have Zero Cycles?
Suppose after squashing there *was* a cycle: `SCC 0 -> SCC 1 -> SCC 0`.  
Then every node in `SCC 0` could round-trip to every node in `SCC 1` — which means they would have been **merged into ONE single SCC** already! Contradiction.

## Why Do People Use It? (The Superpower!)
In a directed graph **with cycles**, you can't run:
- Topo sort
- Longest path / DP (e.g. CSES *Coin Collector*: collect max coins along any path where you can revisit rooms!)

**With Condensation DAG:**
1. Find SCCs (`sccId[u]`).
2. Add up each SCC's value (e.g. sum of coins in that SCC — since once you enter an SCC, you can grab ALL coins inside it!).
3. Build `dag` with edges `sccId[u] -> sccId[v]` whenever `sccId[u] != sccId[v]`.
4. Run **DP / longest path** on `dag` (from folder `03-topo-and-dag`!) in `O(V+E)`.

## Bonus Notes
- **Because we used Kosaraju**, super-node IDs `0..k-1` are **already in topological order** — you don't even have to run topo sort again!
- **Deduplicate edges:** two different nodes in `SCC 0` might both point to `SCC 1`. Sorting + `unique` removes duplicate super-edges so you don't count them twice.

## Complexity
- **Time:** `O(V+E)` *(plus `sort+unique` for deduplicating edges)*.
- **Space:** `O(V+E)`.
