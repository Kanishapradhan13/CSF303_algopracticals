#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

typedef pair<int,int> pii;
const int INF = 1e9;

// ── Bellman-Ford ──────────────────────────────────────
bool bellmanFord(
    int src, int V,
    vector<tuple<int,int,int>>& edges,
    vector<int>& h)
{
    h.assign(V, INF);
    h[src] = 0;
    for (int i = 0; i < V - 1; i++) {
        for (auto& [u, v, w] : edges) {
            if (h[u] != INF && h[u] + w < h[v])
                h[v] = h[u] + w;
        }
    }
    // check negative cycle
    for (auto& [u, v, w] : edges)
        if (h[u] != INF && h[u] + w < h[v])
            return false;
    return true;
}

// ── Dijkstra ──────────────────────────────────────────
vector<int> dijkstra(
    int src, int V,
    vector<vector<pii>>& adj)
{
    vector<int> dist(V, INF);
    dist[src] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// ── Johnson's ─────────────────────────────────────────
void johnsons(int V, vector<tuple<int,int,int>> edges) {
    // Step 1: add virtual node q (index V)
    for (int v = 0; v < V; v++)
        edges.push_back({V, v, 0});

    // Step 2: Bellman-Ford from q to get h[]
    vector<int> h;
    if (!bellmanFord(V, V + 1, edges, h)) {
        cout << "Negative cycle — Johnson's cannot run\n";
        return;
    }

    // Step 3: re-weight  w'(u,v) = w + h[u] - h[v]
    vector<vector<pii>> adj(V);
    for (auto& [u, v, w] : edges) {
        if (u == V) continue;  // skip virtual edges
        adj[u].push_back({v, w + h[u] - h[v]});
    }

    // Step 4: Dijkstra from every node
    cout << "All-pairs shortest paths:\n";
    for (int s = 0; s < V; s++) {
        vector<int> d = dijkstra(s, V, adj);
        for (int t = 0; t < V; t++) {
            // undo re-weighting: d[t] + h[t] - h[s]
            int real = (d[t] == INF) ? INF : d[t] + h[t] - h[s];
            cout << s << " -> " << t << " : ";
            if (real == INF) cout << "INF\n";
            else             cout << real << "\n";
        }
    }
}

int main() {
    int V = 4;
    // edges: {u, v, weight}
    vector<tuple<int,int,int>> edges = {
        {0,1, 3}, {0,3, 7},
        {1,0, 8}, {1,2, 2},
        {2,0, 5}, {2,3, 1},
        {3,0, 2},
    };
    johnsons(V, edges);
    return 0;
}