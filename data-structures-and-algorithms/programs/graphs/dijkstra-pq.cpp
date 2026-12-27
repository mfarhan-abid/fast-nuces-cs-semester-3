#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int INF = 1000000000;

struct Edge {
    int to;
    int w;
};

void dijkstraPQ(vector<vector<Edge>>& g, int src) {
    int n = g.size();
    vector<int> dist(n, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (int i = 0; i < (int)g[u].size(); i++) {
            int v = g[u][i].to;
            int w = g[u][i].w;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        if (dist[i] == INF) cout << "unreachable" << endl;
        else cout << dist[i] << endl;
    }
}

int main() {
    vector<vector<Edge>> g(7);
    int e[9][3] = {{0,1,4},{0,2,2},{1,2,1},{1,3,5},{2,3,8},{2,4,10},{3,4,2},{3,5,6},{4,5,3}};
    for (int i = 0; i < 9; i++) {
        g[e[i][0]].push_back({e[i][1], e[i][2]});
        g[e[i][1]].push_back({e[i][0], e[i][2]});
    }
    dijkstraPQ(g, 0);
    return 0;
}
