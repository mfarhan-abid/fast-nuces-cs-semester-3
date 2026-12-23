#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const int INF = 9999;
int V;
int adj[MAX][MAX];
string nm = "ABCDEFG";

struct Edge {
    int u, v, w;
};

int sp[MAX];
int findSet(int x) {
    while (sp[x] != x) x = sp[x];
    return x;
}

void kruskal(Edge e[], int E) {
    for (int i = 1; i < E; i++) {
        Edge k = e[i];
        int j = i - 1;
        while (j >= 0 && e[j].w > k.w) {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = k;
    }
    for (int i = 0; i < V; i++) sp[i] = i;
    int total = 0, taken = 0;
    for (int i = 0; i < E; i++) {
        cout << nm[e[i].u] << nm[e[i].v] << "(" << e[i].w << ") ";
        if (taken == V - 1) {
            cout << "stop" << endl;
            continue;
        }
        int a = findSet(e[i].u), b = findSet(e[i].v);
        if (a != b) {
            sp[a] = b;
            total += e[i].w;
            taken++;
            cout << "take" << endl;
        } else {
            cout << "reject" << endl;
        }
    }
    cout << "total " << total << endl;
}

void prim(int s) {
    int key[MAX], par[MAX];
    bool in[MAX];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        par[i] = -1;
        in[i] = false;
    }
    key[s] = 0;
    int total = 0;
    for (int it = 0; it < V; it++) {
        int u = -1;
        for (int v = 0; v < V; v++)
            if (!in[v] && (u == -1 || key[v] < key[u])) u = v;
        in[u] = true;
        total += key[u];
        if (par[u] != -1) cout << nm[par[u]] << "-" << nm[u] << "(" << key[u] << ") ";
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !in[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                par[v] = u;
            }
    }
    cout << " total " << total << endl;
}

void kahn() {
    int indeg[MAX] = {0};
    for (int u = 0; u < V; u++)
        for (int v = 0; v < V; v++)
            if (adj[u][v]) indeg[v]++;
    int q[MAX], f = 0, r = 0;
    for (int u = 0; u < V; u++)
        if (indeg[u] == 0) q[r++] = u;
    while (f < r) {
        int u = q[f++];
        cout << nm[u] << " ";
        for (int v = 0; v < V; v++)
            if (adj[u][v]) {
                indeg[v]--;
                if (indeg[v] == 0) q[r++] = v;
            }
    }
    cout << endl;
}

void bellman(Edge e[], int E, int s) {
    int d[MAX];
    for (int i = 0; i < V; i++) d[i] = INF;
    d[s] = 0;
    for (int pass = 1; pass <= V - 1; pass++) {
        bool ch = false;
        for (int i = 0; i < E; i++)
            if (d[e[i].u] != INF && d[e[i].u] + e[i].w < d[e[i].v]) {
                d[e[i].v] = d[e[i].u] + e[i].w;
                ch = true;
            }
        cout << "pass " << pass << ": ";
        for (int i = 0; i < V; i++) {
            if (d[i] == INF) cout << nm[i] << "=inf ";
            else cout << nm[i] << "=" << d[i] << " ";
        }
        cout << endl;
        if (!ch) break;
    }
}

int main() {
    cout << "== D3: Kahn (A->C, B->C, B->D, C->E, D->E, E->F) ==" << endl;
    V = 6;
    int d3[6][2] = {{0,2},{1,2},{1,3},{2,4},{3,4},{4,5}};
    for (int i = 0; i < 6; i++) adj[d3[i][0]][d3[i][1]] = 1;
    kahn();

    cout << "== D4: Prim from A and Kruskal ==" << endl;
    V = 5;
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++) adj[i][j] = 0;
    Edge d4[7] = {{0,1,2},{0,2,3},{1,2,1},{1,3,4},{2,3,5},{2,4,6},{3,4,4}};
    for (int i = 0; i < 7; i++) {
        adj[d4[i].u][d4[i].v] = d4[i].w;
        adj[d4[i].v][d4[i].u] = d4[i].w;
    }
    prim(0);
    kruskal(d4, 7);

    cout << "== D5: Bellman-Ford, edge order AB AC CB ==" << endl;
    V = 3;
    Edge d5[3] = {{0,1,2},{0,2,5},{2,1,-4}};
    bellman(d5, 3, 0);

    cout << "== D6: Bellman-Ford worst edge order (DC, CB, BA... from A) ==" << endl;
    V = 4;
    Edge d6[3] = {{2,3,1},{1,2,1},{0,1,1}};
    bellman(d6, 3, 0);
    return 0;
}
