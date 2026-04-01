# Graph Algorithms — Quick Reference

---

## 1. Floyd–Warshall

**Description:**
Finds the shortest path between **every pair of nodes** in a weighted graph. Uses dynamic programming by iteratively checking whether routing through an intermediate node `k` gives a shorter path from `i` to `j`. Works with negative edge weights but cannot handle negative cycles (detects them via `dist[i][i] < 0`).

**Formula:** `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`

| Complexity | Value | Notes |
|------------|-------|-------|
| Time | **O(V³)** | 3 nested loops over V nodes |
| Space | **O(V²)** | n × n distance matrix |
| Negative edges | Yes | Handles negative weights |
| Negative cycle | Detects | Check `dist[i][i] < 0` |
| Output | All-pairs | Every i → j shortest path |

**Best for:** Small to medium dense graphs (V ≤ 400), when simplicity matters.

---

## 2. Johnson's Algorithm

**Description:**
Finds the shortest path between **every pair of nodes**, but faster than Floyd–Warshall on **sparse graphs**. It works in 4 steps:
1. Add a virtual node `q` connected to all nodes with weight `0`
2. Run **Bellman-Ford** from `q` to compute a height value `h[v]` for each node
3. **Re-weight** all edges: `w'(u,v) = w + h[u] - h[v]` (removes negatives)
4. Run **Dijkstra** from every node on the re-weighted graph, then undo the re-weighting

| Complexity | Value | Notes |
|------------|-------|-------|
| Time | **O(V · E · log V)** | Dijkstra × V nodes |
| Bellman-Ford step | **O(V · E)** | One-time re-weighting cost |
| Space | **O(V + E)** | Adjacency list + `h[]` array |
| Negative edges | Yes | Removed via re-weighting |
| Negative cycle | Detects | Bellman-Ford catches it |
| Output | All-pairs | Every i → j shortest path |

**Best for:** Large sparse graphs where `E ≪ V²`. Faster than Floyd–Warshall in practice for these cases.

---

## 3. Borůvka's Algorithm

**Description:**
Finds the **Minimum Spanning Tree (MST)** — the subset of edges that connects all nodes with minimum total weight. ⚠️ This solves a **different problem** from the two above (MST, not shortest paths).

In each round, every connected component simultaneously picks its cheapest outgoing edge. Components then merge. Since components at least halve each round, it converges in `O(log V)` rounds. Uses **Union-Find (DSU)** with path compression and union by rank.

| Complexity | Value | Notes |
|------------|-------|-------|
| Time | **O(E · log V)** | O(log V) rounds × O(E) per round |
| Space | **O(V + E)** | DSU array + edge list |
| Rounds | **O(log V)** | Components halve each round |
| Negative edges | Yes | Still finds correct MST |
| Parallel friendly |  Yes | Best MST algorithm for parallel/distributed systems |
| Output | MST only | Not shortest paths! |

**Best for:** Distributed/parallel MST computation. Each component can find its cheapest edge independently.

---

## Summary Comparison

| Feature | Floyd–Warshall | Johnson's | Borůvka's |
|---------|:--------------:|:---------:|:---------:|
| Problem | All-pairs SP | All-pairs SP | MST |
| Time | O(V³) | O(VE log V) | O(E log V) |
| Space | O(V²) | O(V + E) | O(V + E) |
| Negative edges | yes| yes | yes |
| Best graph type | Dense | Sparse | Any |
| Approach | Dynamic prog. | BF + Dijkstra | Union-Find greedy |
| Code complexity | Simple | Complex | Moderate |