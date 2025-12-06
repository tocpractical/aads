#include <bits/stdc++.h>
using namespace std;
struct Edge {
    int u, v, w;};
int main() {
    int n, m, s;
    cout << "Enter number of vertices, edges and source vertex: ";
    cin >> n >> m >> s;
    vector<Edge> e(m);
    cout << "Enter edges in format (u v w) each:\n";
    for (int i = 0; i < m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    const int INF = INT_MAX;
    vector<int> dist(n, INF);
    dist[s] = 0;
    for (int i = 1; i <= n - 1; i++) {
        cout << "Iteration " << i << ":\n";
        for (int j = 0; j < m; j++) {
            int u = e[j].u, v = e[j].v, w = e[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                cout <<"Updated distance of vertex "<<v<<" to "<<dist[v]<<" via edge ("<<u<<"->"<<v<<")\n";
            }
        }
    }
    bool neg = false;
    for (int j = 0; j < m; j++) {
        int u = e[j].u, v = e[j].v, w = e[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) neg = true;}
    if (neg) cout << "Negative weight cycle detected in the graph\n";
    else {
        for (int i = 0; i < n; i++) {
            if (dist[i] == INF) cout << "Vertex " << i << ": INF (unreachable)\n";
            else cout << "Vertex " << i << ": shortest distance = " << dist[i] << "\n";
        }
    }
}
