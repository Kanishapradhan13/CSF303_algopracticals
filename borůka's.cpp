#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Edge {
    int u, v, w;
};

// ── Union-Find ────────────────────────────────────────
struct DSU {
    vector<int> parent, rank;
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);  // path compression
        return parent[x];
    }
    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (rank[rx] < rank[ry]) swap(rx, ry);
        parent[ry] = rx;
        if (rank[rx] == rank[ry]) rank[rx]++;
        return true;
    }
};

// ── Borůvka's MST ─────────────────────────────────────
int boruvka(int V, vector<Edge>& edges) {
    DSU dsu(V);
    int mstCost = 0;
    int components = V;

    while (components > 1) {
        // cheapest[c] = index of cheapest edge leaving component c
        vector<int> cheapest(V, -1);

        for (int i = 0; i < (int)edges.size(); i++) {
            int ru = dsu.find(edges[i].u);
            int rv = dsu.find(edges[i].v);
            if (ru == rv) continue;  // same component

            if (cheapest[ru] == -1 ||
                edges[i].w < edges[cheapest[ru]].w)
                cheapest[ru] = i;

            if (cheapest[rv] == -1 ||
                edges[i].w < edges[cheapest[rv]].w)
                cheapest[rv] = i;
        }

        // merge components via cheapest edges
        for (int c = 0; c < V; c++) {
            if (cheapest[c] == -1) continue;
            Edge& e = edges[cheapest[c]];
            if (dsu.unite(e.u, e.v)) {
                mstCost += e.w;
                components--;
                cout << "MST edge: " << e.u
                     << " -- " << e.v
                     << "  (w=" << e.w << ")\n";
            }
        }
    }
    return mstCost;
}

int main() {
    int V = 4;
    vector<Edge> edges = {
        {0, 1, 10},
        {0, 2,  6},
        {0, 3,  5},
        {1, 3, 15},
        {2, 3,  4},
    };

    int cost = boruvka(V, edges);
    cout << "Total MST cost: " << cost << "\n";
    // Output: 19  (edges: 2-3=4, 0-3=5, 0-1=10)
    return 0;
}