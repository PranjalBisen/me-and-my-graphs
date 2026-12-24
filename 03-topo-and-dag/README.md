# Topological Sort & DAGs

Topics in this folder (each has its own code + notes):

1. **Kahn's Algorithm (BFS)** — [KahnsAlgoTopoSort.cpp](KahnsAlgoTopoSort.cpp) | [KahnsAlgoTopoSort.md](KahnsAlgoTopoSort.md)
   - In-degree + multi-source BFS; gives cycle detection for free.
2. **Post-Order DFS Topo Sort** — [PostOrderDFSTopoSort.cpp](PostOrderDFSTopoSort.cpp) | [PostOrderDFSTopoSort.md](PostOrderDFSTopoSort.md)
   - Push after exploring all neighbors, then reverse (and why pre-order fails).
3. **Shortest & Longest Path in a DAG** — [ShortestLongestPathDAG.cpp](ShortestLongestPathDAG.cpp) | [ShortestLongestPathDAG.md](ShortestLongestPathDAG.md)
   - One-pass relaxation in topo order in `O(V+E)` — works with negative weights too.




