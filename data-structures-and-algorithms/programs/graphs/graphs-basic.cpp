#include <iostream>
using namespace std;

const int MAX = 10;
const int INF = 9999;

int V;
int adj[MAX][MAX];

struct Node {
    int vertex;
    int weight;
    Node* next;
};
Node* head[MAX];

void initGraph(int n) {
    V = n;
    for (int i = 0; i < V; i++) {
        head[i] = NULL;
        for (int j = 0; j < V; j++) {
            adj[i][j] = 0;
        }
    }
}

void insertList(int u, int v, int w) {
    Node* n = new Node;
    n->vertex = v;
    n->weight = w;
    n->next = head[u];
    head[u] = n;
}

void addEdge(int u, int v, int w, bool directed) {
    adj[u][v] = w;
    insertList(u, v, w);
    if (!directed) {
        adj[v][u] = w;
        insertList(v, u, w);
    }
}

void freeLists() {
    for (int u = 0; u < V; u++) {
        Node* cur = head[u];
        while (cur != NULL) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head[u] = NULL;
    }
}

void printMatrix() {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
}

void printList() {
    for (int u = 0; u < V; u++) {
        cout << u << " -> ";
        Node* cur = head[u];
        while (cur != NULL) {
            cout << cur->vertex << "(" << cur->weight << ") ";
            cur = cur->next;
        }
        cout << endl;
    }
}

void BFS(int start) {
    bool visited[MAX] = {false};
    int q[MAX];
    int front = 0, rear = 0;
    visited[start] = true;
    q[rear++] = start;
    while (front < rear) {
        int u = q[front++];
        cout << u << " ";
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                q[rear++] = v;
            }
        }
    }
    cout << endl;
}

void DFSrec(int u, bool visited[]) {
    visited[u] = true;
    cout << u << " ";
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0 && !visited[v]) {
            DFSrec(v, visited);
        }
    }
}

void DFS(int start) {
    bool visited[MAX] = {false};
    DFSrec(start, visited);
    cout << endl;
}

void topoSortKahn() {
    int indeg[MAX] = {0};
    for (int u = 0; u < V; u++) {
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0) indeg[v]++;
        }
    }
    int q[MAX];
    int front = 0, rear = 0;
    for (int u = 0; u < V; u++) {
        if (indeg[u] == 0) q[rear++] = u;
    }
    int count = 0;
    while (front < rear) {
        int u = q[front++];
        cout << u << " ";
        count++;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0) {
                indeg[v]--;
                if (indeg[v] == 0) q[rear++] = v;
            }
        }
    }
    cout << endl;
    if (count != V) cout << "Cycle found: no topological order" << endl;
}

int pickMin(int dist[], bool done[]) {
    int u = -1;
    for (int v = 0; v < V; v++) {
        if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v;
    }
    return u;
}

void dijkstra(int src) {
    int dist[MAX], parent[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[src] = 0;
    for (int count = 0; count < V; count++) {
        int u = pickMin(dist, done);
        if (dist[u] == INF) break;
        done[u] = true;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !done[v] && dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
        }
    }
    for (int i = 0; i < V; i++) {
        cout << i << ": dist " << dist[i] << ", parent " << parent[i] << endl;
    }
}

void prim() {
    int key[MAX], parent[MAX];
    bool inMST[MAX];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[0] = 0;
    int total = 0;
    for (int count = 0; count < V; count++) {
        int u = pickMin(key, inMST);
        if (key[u] == INF) {
            cout << "Graph not connected: no spanning tree" << endl;
            return;
        }
        inMST[u] = true;
        total += key[u];
        if (parent[u] != -1) cout << parent[u] << "-" << u << " (" << key[u] << ")" << endl;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && !inMST[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                parent[v] = u;
            }
        }
    }
    cout << "Total = " << total << endl;
}

struct Edge {
    int u, v, w;
};

int setParent[MAX];

int findSet(int x) {
    while (setParent[x] != x) x = setParent[x];
    return x;
}

void kruskal() {
    Edge e[MAX * MAX];
    int E = 0;
    for (int u = 0; u < V; u++) {
        for (int v = u + 1; v < V; v++) {
            if (adj[u][v] != 0) {
                e[E].u = u;
                e[E].v = v;
                e[E].w = adj[u][v];
                E++;
            }
        }
    }
    for (int i = 1; i < E; i++) {
        Edge key = e[i];
        int j = i - 1;
        while (j >= 0 && e[j].w > key.w) {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = key;
    }
    for (int i = 0; i < V; i++) setParent[i] = i;
    int total = 0, taken = 0;
    for (int i = 0; i < E && taken < V - 1; i++) {
        int a = findSet(e[i].u);
        int b = findSet(e[i].v);
        if (a != b) {
            setParent[a] = b;
            total += e[i].w;
            taken++;
            cout << e[i].u << "-" << e[i].v << " (" << e[i].w << ") taken" << endl;
        } else {
            cout << e[i].u << "-" << e[i].v << " (" << e[i].w << ") rejected: cycle" << endl;
        }
    }
    if (taken < V - 1) cout << "Graph not connected: no spanning tree" << endl;
    else cout << "Total = " << total << endl;
}

int main() {
    initGraph(6);
    addEdge(0, 1, 4, false);
    addEdge(0, 2, 2, false);
    addEdge(1, 2, 1, false);
    addEdge(1, 3, 5, false);
    addEdge(2, 3, 8, false);
    addEdge(2, 4, 10, false);
    addEdge(3, 4, 2, false);
    addEdge(3, 5, 6, false);
    addEdge(4, 5, 3, false);

    cout << "--- Matrix ---" << endl;
    printMatrix();
    cout << "--- List ---" << endl;
    printList();
    cout << "--- BFS from 0 ---" << endl;
    BFS(0);
    cout << "--- DFS from 0 ---" << endl;
    DFS(0);
    cout << "--- Dijkstra from 0 ---" << endl;
    dijkstra(0);
    cout << "--- Prim from 0 ---" << endl;
    prim();
    cout << "--- Kruskal ---" << endl;
    kruskal();
    freeLists();

    cout << "--- Topological sort (Lab 11 DAG) ---" << endl;
    initGraph(6);
    addEdge(5, 2, 1, true);
    addEdge(5, 0, 1, true);
    addEdge(4, 0, 1, true);
    addEdge(4, 1, 1, true);
    addEdge(2, 3, 1, true);
    addEdge(3, 1, 1, true);
    topoSortKahn();
    freeLists();

    cout << "--- Topological sort with a cycle ---" << endl;
    initGraph(3);
    addEdge(0, 1, 1, true);
    addEdge(1, 2, 1, true);
    addEdge(2, 0, 1, true);
    topoSortKahn();
    freeLists();

    cout << "--- Empty graph (1 vertex, no edges) ---" << endl;
    initGraph(1);
    BFS(0);
    dijkstra(0);
    freeLists();

    cout << "--- Disconnected: BFS from 0 misses 2,3 ---" << endl;
    initGraph(4);
    addEdge(0, 1, 7, false);
    addEdge(2, 3, 5, false);
    BFS(0);
    dijkstra(0);
    prim();
    kruskal();
    freeLists();
    return 0;
}
