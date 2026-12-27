#include <iostream>
#include <string>
using namespace std;

const int MAX = 12;
const int INF = 9999;
int V;
int adj[MAX][MAX];
string name[MAX];

void initGraph(int n, string labels) {
    V = n;
    for (int i = 0; i < V; i++) {
        name[i] = labels.substr(i, 1);
        for (int j = 0; j < V; j++) adj[i][j] = 0;
    }
}

int id(char c, string labels) {
    return (int)labels.find(c);
}

struct Edge {
    int u, v, w;
};

string d2s(int d) {
    if (d == INF) return "inf";
    return to_string(d);
}

void bfsTrace(int s) {
    int dist[MAX], par[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        par[i] = -1;
    }
    int q[MAX], front = 0, rear = 0;
    dist[s] = 0;
    q[rear++] = s;
    cout << "start: Q = [" << name[s] << "]" << endl;
    string order = "";
    while (front < rear) {
        int u = q[front++];
        order += name[u] + " ";
        string added = "";
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && dist[v] == INF) {
                dist[v] = dist[u] + 1;
                par[v] = u;
                q[rear++] = v;
                added += name[v] + "(d=" + to_string(dist[v]) + ",p=" + name[u] + ") ";
            }
        }
        cout << "dequeue " << name[u] << ": add " << (added == "" ? "nothing " : added) << "| Q = [";
        for (int i = front; i < rear; i++) cout << name[q[i]] << (i + 1 < rear ? " " : "");
        cout << "]" << endl;
    }
    cout << "BFS order: " << order << endl;
    cout << "tree edges: ";
    for (int v = 0; v < V; v++)
        if (par[v] != -1) cout << name[par[v]] << name[v] << " ";
    cout << endl;
}

void dijkstraTrace(int s) {
    int dist[MAX], par[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        par[i] = -1;
        done[i] = false;
    }
    dist[s] = 0;
    cout << "pick | ";
    for (int i = 0; i < V; i++) cout << name[i] << "\t";
    cout << endl;
    for (int it = 0; it < V; it++) {
        int u = -1;
        for (int v = 0; v < V; v++)
            if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (dist[u] == INF) break;
        done[u] = true;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !done[v] && dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                par[v] = u;
            }
        }
        cout << name[u] << "    | ";
        for (int i = 0; i < V; i++) cout << d2s(dist[i]) << (done[i] ? "*" : "") << "\t";
        cout << endl;
    }
    cout << "parent: ";
    for (int i = 0; i < V; i++) cout << name[i] << "<-" << (par[i] == -1 ? "-" : name[par[i]]) << " ";
    cout << endl;
}

void primTrace(int s) {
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
        if (par[u] == -1) cout << "step " << it + 1 << ": start at " << name[u];
        else cout << "step " << it + 1 << ": add " << name[par[u]] << "-" << name[u] << " (" << key[u] << ")";
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !in[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                par[v] = u;
            }
        }
        cout << "   keys: ";
        for (int i = 0; i < V; i++)
            if (!in[i]) cout << name[i] << "=" << d2s(key[i]) << " ";
        cout << endl;
    }
    cout << "total = " << total << endl;
}

int sp[MAX];
int findSet(int x) {
    while (sp[x] != x) x = sp[x];
    return x;
}

void kruskalTrace(Edge e[], int E, bool sortFirst) {
    if (sortFirst) {
        for (int i = 1; i < E; i++) {
            Edge k = e[i];
            int j = i - 1;
            while (j >= 0 && e[j].w > k.w) {
                e[j + 1] = e[j];
                j--;
            }
            e[j + 1] = k;
        }
    }
    for (int i = 0; i < V; i++) sp[i] = i;
    int total = 0, taken = 0;
    for (int i = 0; i < E; i++) {
        cout << name[e[i].u] << name[e[i].v] << "(" << e[i].w << ") ";
        if (taken == V - 1) {
            cout << "not needed (already V-1 edges)" << endl;
            continue;
        }
        int a = findSet(e[i].u), b = findSet(e[i].v);
        if (a != b) {
            sp[a] = b;
            total += e[i].w;
            taken++;
            cout << "take" << endl;
        } else {
            cout << "reject: cycle" << endl;
        }
    }
    cout << "edges " << taken << ", total " << total << endl;
}

void kahnTrace() {
    int indeg[MAX] = {0};
    for (int u = 0; u < V; u++)
        for (int v = 0; v < V; v++)
            if (adj[u][v] != 0) indeg[v]++;
    cout << "indegree: ";
    for (int i = 0; i < V; i++) cout << name[i] << "=" << indeg[i] << " ";
    cout << endl;
    int q[MAX], front = 0, rear = 0;
    for (int u = 0; u < V; u++)
        if (indeg[u] == 0) q[rear++] = u;
    string order = "";
    while (front < rear) {
        int u = q[front++];
        order += name[u] + " ";
        string dec = "";
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0) {
                indeg[v]--;
                dec += name[v] + "->" + to_string(indeg[v]) + " ";
                if (indeg[v] == 0) q[rear++] = v;
            }
        }
        cout << "out " << name[u] << ": " << dec << "| Q = [";
        for (int i = front; i < rear; i++) cout << name[q[i]] << (i + 1 < rear ? " " : "");
        cout << "]  order: " << order << endl;
    }
}

bool validTopo(string order, string labels) {
    int pos[MAX];
    for (int i = 0; i < (int)order.size(); i++) pos[id(order[i], labels)] = i;
    for (int u = 0; u < V; u++)
        for (int v = 0; v < V; v++)
            if (adj[u][v] != 0 && pos[u] > pos[v]) return false;
    return true;
}

void bellmanTrace(Edge e[], int E, int s) {
    int dist[MAX];
    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[s] = 0;
    for (int pass = 1; pass <= V - 1; pass++) {
        bool changed = false;
        for (int i = 0; i < E; i++) {
            if (dist[e[i].u] != INF && dist[e[i].u] + e[i].w < dist[e[i].v]) {
                dist[e[i].v] = dist[e[i].u] + e[i].w;
                changed = true;
            }
        }
        cout << "iteration " << pass << ": ";
        for (int i = 0; i < V; i++) cout << name[i] << "=" << d2s(dist[i]) << " ";
        cout << endl;
        if (!changed) {
            cout << "no change -> stop" << endl;
            break;
        }
    }
}

int main() {
    string L = "ABCDEFGHI";
    Edge clrs[14] = {{0,1,4},{0,7,8},{1,2,8},{1,7,11},{2,3,7},{2,5,4},{2,8,2},
                     {3,4,9},{3,5,14},{4,5,10},{5,6,2},{6,7,1},{6,8,6},{7,8,7}};

    cout << "##### F21 Q7b: BFS from A (edges ab ah bc bh cd cf ci de df ef fg gh gi hi)" << endl;
    initGraph(9, L);
    for (int i = 0; i < 14; i++) {
        adj[clrs[i].u][clrs[i].v] = clrs[i].w;
        adj[clrs[i].v][clrs[i].u] = clrs[i].w;
    }
    bfsTrace(0);

    cout << endl << "##### F21 Q7d: given edge order, reject cycles" << endl;
    Edge ord[14];
    for (int i = 0; i < 14; i++) ord[i] = clrs[i];
    kruskalTrace(ord, 14, false);

    cout << endl << "##### Same graph, real Kruskal (sorted)" << endl;
    for (int i = 0; i < 14; i++) ord[i] = clrs[i];
    kruskalTrace(ord, 14, true);

    cout << endl << "##### Same graph, Prim from A" << endl;
    primTrace(0);

    cout << endl << "##### Same graph, Dijkstra from A (undirected)" << endl;
    dijkstraTrace(0);

    cout << endl << "##### F21 Q7c: Bellman-Ford from A, edges directed as listed" << endl;
    initGraph(9, L);
    bellmanTrace(clrs, 14, 0);

    string F = "01234567";
    Edge f23[13] = {{5,4,35},{4,7,37},{5,7,28},{5,1,32},{4,0,38},{0,2,26},{3,7,39},
                    {1,3,29},{7,2,34},{6,2,40},{3,6,52},{6,0,58},{6,4,93}};
    cout << endl << "##### F23 Q3a: Kahn topological sort" << endl;
    initGraph(8, F);
    for (int i = 0; i < 13; i++) adj[f23[i].u][f23[i].v] = f23[i].w;
    kahnTrace();
    cout << "paper's DFS answer 51364702 valid? " << (validTopo("51364702", F) ? "yes" : "no") << endl;

    cout << endl << "##### F23 Q3b: Kruskal (edges treated undirected, weight x100)" << endl;
    Edge k23[13];
    for (int i = 0; i < 13; i++) k23[i] = f23[i];
    kruskalTrace(k23, 13, true);

    cout << endl << "##### Lab 11 graph: Dijkstra from 0" << endl;
    string N = "012345";
    initGraph(6, N);
    Edge lab[9] = {{0,1,4},{0,2,2},{1,2,1},{1,3,5},{2,3,8},{2,4,10},{3,4,2},{3,5,6},{4,5,3}};
    for (int i = 0; i < 9; i++) {
        adj[lab[i].u][lab[i].v] = lab[i].w;
        adj[lab[i].v][lab[i].u] = lab[i].w;
    }
    dijkstraTrace(0);
    cout << endl << "##### Lab 11 graph: Prim from 0" << endl;
    primTrace(0);
    return 0;
}
