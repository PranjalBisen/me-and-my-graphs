# me-and-my-graphs

Personal C++ graph algorithms repo — built step by step from basic traversals up to Max-Flow, Eulerian paths, and Binary Lifting LCA.  
Each topic pairs clean, compact C++ code with a short, intuition-first `.md` note so revising later takes seconds.

---

## Table of Contents

| # | Topic | Files (Code & Notes) | Core Idea |
|---|---|---|---|
| **01** | **Traversals** | [bfs.cpp](01-traversals/bfs.cpp) · [dfs.cpp](01-traversals/dfs.cpp) | BFS (adj list), Multi-source BFS (parallel waves / shortest dist), DFS (4-dir grid), Multi-source DFS (reachability) |
| **02** | **Bipartite & Coloring** | [bipartiteBFS.cpp](02-bipartite-coloring/bipartiteBFS.cpp) · [bipartiteDFS.cpp](02-bipartite-coloring/bipartiteDFS.cpp) · [README.md](02-bipartite-coloring/README.md)<br>[welshPowell.cpp](02-bipartite-coloring/welshPowell.cpp) · [WelshPowell.md](02-bipartite-coloring/WelshPowell.md) | 2-coloring with `1-color[node]` (exact, detects odd cycles), plus Welsh-Powell greedy coloring heuristic for general graphs |
| **03** | **Topo Sort & DAGs** | [KahnsAlgoTopoSort.cpp](03-topo-and-dag/KahnsAlgoTopoSort.cpp) · [KahnsAlgoTopoSort.md](03-topo-and-dag/KahnsAlgoTopoSort.md)<br>[PostOrderDFSTopoSort.cpp](03-topo-and-dag/PostOrderDFSTopoSort.cpp) · [PostOrderDFSTopoSort.md](03-topo-and-dag/PostOrderDFSTopoSort.md)<br>[ShortestLongestPathDAG.cpp](03-topo-and-dag/ShortestLongestPathDAG.cpp) · [ShortestLongestPathDAG.md](03-topo-and-dag/ShortestLongestPathDAG.md) | Linear dependency order on DAGs via BFS in-degree (free cycle check) or post-order DFS; one-pass `O(V+E)` shortest/longest path (handles negative weights) |
| **04** | **Shortest Paths** | [Dijkstra.cpp](04-shortest-paths/Dijkstra.cpp) · [Dijkstra.md](04-shortest-paths/Dijkstra.md)<br>[AStar.cpp](04-shortest-paths/AStar.cpp) · [AStar.md](04-shortest-paths/AStar.md)<br>[BellmanFord.cpp](04-shortest-paths/BellmanFord.cpp) · [BellmanFord.md](04-shortest-paths/BellmanFord.md)<br>[FloydWarshall.cpp](04-shortest-paths/FloydWarshall.cpp) · [FloydWarshall.md](04-shortest-paths/FloydWarshall.md) | Dijkstra (min-heap, `wt>=0`), A\* (heuristic-guided for a known target), Bellman-Ford (`n-1` passes, negative weights & cycles), Floyd-Warshall (all-pairs `O(V^3)`) |
| **05** | **DSU & MST** | [DisjointSetUnion.cpp](05-dsu-and-mst/DisjointSetUnion.cpp) · [DisjointSetUnion.md](05-dsu-and-mst/DisjointSetUnion.md)<br>[KruskalsMST.cpp](05-dsu-and-mst/KruskalsMST.cpp) · [KruskalsMST.md](05-dsu-and-mst/KruskalsMST.md)<br>[PrimsMST.cpp](05-dsu-and-mst/PrimsMST.cpp) · [PrimsMST.md](05-dsu-and-mst/PrimsMST.md) | Union-Find with path compression + rank/size (`~O(1)`), Kruskal's (cheapest edges + DSU), Prim's (growing blob + min-heap) |
| **06** | **SCC & Condensation** | [KosarajusSCC.cpp](06-scc-condensation/KosarajusSCC.cpp) · [KosarajusSCC.md](06-scc-condensation/KosarajusSCC.md)<br>[TarjansSCC.cpp](06-scc-condensation/TarjansSCC.cpp) · [TarjansSCC.md](06-scc-condensation/TarjansSCC.md)<br>[CondensationDAG.cpp](06-scc-condensation/CondensationDAG.cpp) · [CondensationDAG.md](06-scc-condensation/CondensationDAG.md) | Directed round-trip islands via Kosaraju (2 DFS + flip edges) or Tarjan (1 DFS, `tin/low/onStack`), then squash SCCs into a DAG |
| **07** | **Bridges & Articulation** | [TarjansBridges.cpp](07-bridges-and-articulation/TarjansBridges.cpp) · [TarjansBridges.md](07-bridges-and-articulation/TarjansBridges.md)<br>[ArticulationPoints.cpp](07-bridges-and-articulation/ArticulationPoints.cpp) · [ArticulationPoints.md](07-bridges-and-articulation/ArticulationPoints.md) | Undirected critical edges (`low[v]>tin[u]`, Robbins' Theorem note) and cut vertices (`low[v]>=tin[u]`, root `children>1`) |
| **08** | **Network Flow** | [DinicsMaxFlow.cpp](08-network-flow/DinicsMaxFlow.cpp) · [DinicsMaxFlow.md](08-network-flow/DinicsMaxFlow.md)<br>[MinCut.cpp](08-network-flow/MinCut.cpp) · [MinCut.md](08-network-flow/MinCut.md) | Residual/undo edges + level-graph BFS + current-arc DFS for Max-Flow; 1 BFS on leftover `cap>0` extracts the exact Min-Cut |
| **09** | **Eulerian Paths** | [EulerianCheck.cpp](09-eulerian/EulerianCheck.cpp) · [EulerianCheck.md](09-eulerian/EulerianCheck.md)<br>[HierholzersDirected.cpp](09-eulerian/HierholzersDirected.cpp) · [HierholzersDirected.md](09-eulerian/HierholzersDirected.md)<br>[HierholzersUndirected.cpp](09-eulerian/HierholzersUndirected.cpp) · [HierholzersUndirected.md](09-eulerian/HierholzersUndirected.md) | Degree checks for using every edge exactly once + Hierholzer's post-order DFS (`pop_back()` / `used[edgeId]`) |
| **10** | **Trees as Graphs** | [EulerTour.cpp](10-trees-as-graphs/EulerTour.cpp) · [EulerTour.md](10-trees-as-graphs/EulerTour.md)<br>[TreeDiameter.cpp](10-trees-as-graphs/TreeDiameter.cpp) · [TreeDiameter.md](10-trees-as-graphs/TreeDiameter.md)<br>[BinaryLiftingLCA.cpp](10-trees-as-graphs/BinaryLiftingLCA.cpp) · [BinaryLiftingLCA.md](10-trees-as-graphs/BinaryLiftingLCA.md) | Flatten subtrees to `[tin[u]..tout[u]]`, longest tree path (2-BFS & DP), `O(log n)` k-th ancestor / LCA / tree distance |

---

## Quick Picker (Which Algorithm Do I Use?)

- **Unweighted shortest path:** BFS (`01`) — or Multi-source BFS for nearest of several starts
- **2-coloring / odd cycle check:** Bipartite BFS/DFS (`02`)
- **Task order / cycle check in directed graph:** Kahn's (`03`)
- **Shortest/longest path in a DAG (even negative weights):** Topo order relaxation (`03`)
- **Weighted shortest path (`wt>=0`):** Dijkstra (`04`) — or A\* if targeting 1 known destination
- **Negative weights / negative cycle detection:** Bellman-Ford (`04`)
- **All-pairs shortest path (`n<=400-500`):** Floyd-Warshall (`04`)
- **Dynamic connectivity / cycle check (undirected):** DSU (`05`)
- **Minimum Spanning Tree:** Kruskal's for edge list / sparse, Prim's for adj list / dense (`05`)
- **Round-trip groups in directed graph (or DP on cyclic directed graph):** Kosaraju / Tarjan SCC → Condensation DAG (`06`)
- **Critical single edge / single node (undirected):** Tarjan Bridges / Articulation Points (`07`)
- **Max throughput / min edges to separate `s` and `t`:** Dinic's Max-Flow → Min-Cut (`08`)
- **Use every edge exactly once:** Degree check → Hierholzer's (`09`)
- **Subtree queries / longest tree path / repeated LCA or distance queries:** Euler Tour / Diameter / Binary Lifting (`10`)

---

## Time Complexity Snapshot

| Algorithm | Time | Space |
|---|---|---|
| BFS / DFS / Bipartite | `O(V+E)` | `O(V)` |
| Welsh-Powell (heuristic) | `O(V log V + V*(V+E))` | `O(V)` |
| Kahn's / Post-Order Topo / DAG Path | `O(V+E)` | `O(V)` |
| Dijkstra / A\* (worst case) | `O((V+E) log V)` | `O(V+E)` |
| Bellman-Ford | `O(V*E)` | `O(V)` |
| Floyd-Warshall | `O(V^3)` | `O(V^2)` |
| DSU (per op, amortized) | `O(α(n)) ≈ O(1)` | `O(V)` |
| Kruskal's / Prim's MST | `O(E log E)` / `O(E log V)` | `O(V)` / `O(V+E)` |
| Kosaraju / Tarjan SCC | `O(V+E)` | `O(V+E)` / `O(V)` |
| Bridges / Articulation Points | `O(V+E)` | `O(V)` |
| Dinic's Max-Flow | `O(V^2*E)` (`O(E√V)` unit/bipartite) | `O(V+E)` |
| Hierholzer's (Directed / Undirected) | `O(V+E)` | `O(V+E)` |
| Euler Tour / Tree Diameter | `O(n)` | `O(n)` |
| Binary Lifting (build / query) | `O(n log n)` / `O(log n)` | `O(n log n)` |
