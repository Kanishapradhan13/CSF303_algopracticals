#include <iostream>
#include <vector>
#include <climits>
using namespace std;

const int INF = 1e9;  // use 1e9 not INT_MAX (avoids overflow)

void floydWarshall(vector<vector<int>>& dist, int V) {
    // k = intermediate node
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // avoid INF + INF overflow
                if (dist[i][k] != INF && dist[k][j] != INF)
                    dist[i][j] = min(dist[i][j],
                                     dist[i][k] + dist[k][j]);
            }
        }
    }

    // check for negative cycles
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            cout << "Negative cycle detected!\n";
            return;
        }
    }
}

int main() {
    int V = 4;
    // adjacency matrix — INF means no direct edge
    vector<vector<int>> dist = {
        {  0,   3, INF,   7},
        {  8,   0,   2, INF},
        {  5, INF,   0,   1},
        {  2, INF, INF,   0},
    };

    floydWarshall(dist, V);

    // print result matrix
    cout << "Shortest distances:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) cout << "INF ";
            else                   cout << dist[i][j] << "   ";
        }
        cout << "\n";
    }
    return 0;
}