#include <iostream>
using namespace std;

const int MAX = 12;
const int INF = 9999;

int V;
int adj[MAX][MAX];

void initGraph(int n) {
    V = n;
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;
}

void addEdge(int u, int v, int w, bool directed) {
    adj[u][v] = w;
    if (!directed) adj[v][u] = w;
}

// CASE 1: all roads two-way? (F24 Q3i)
bool allBidirectional() {
    for (int i = 0; i < V; i++)
        for (int j = i + 1; j < V; j++)
            if (adj[i][j] != adj[j][i]) return false;
    return true;
}

// CASE 2: path exists, recursive DFS (F24 Q3ii)
bool pathDFS(int u, int dest, bool visited[]) {
    if (u == dest) return true;
    visited[u] = true;
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0 && !visited[v]) {
            if (pathDFS(v, dest, visited)) return true;
        }
    }
    return false;
}

bool pathExists(int src, int dest) {
    bool visited[MAX] = {false};
    return pathDFS(src, dest, visited);
}

// CASE 3: DFS with an explicit stack (no recursion)
void DFSstack(int start) {
    bool visited[MAX] = {false};
    int st[MAX * MAX];
    int top = -1;
    st[++top] = start;
    while (top >= 0) {
        int u = st[top--];
        if (visited[u]) continue;
        visited[u] = true;
        cout << u << " ";
        for (int v = V - 1; v >= 0; v--) {
            if (adj[u][v] != 0 && !visited[v]) st[++top] = v;
        }
    }
    cout << endl;
}

// CASE 4: count connected components (disconnected graph)
void markDFS(int u, bool visited[]) {
    visited[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] != 0 && !visited[v]) markDFS(v, visited);
}

int countComponents() {
    bool visited[MAX] = {false};
    int count = 0;
    for (int u = 0; u < V; u++) {
        if (!visited[u]) {
            count++;
            markDFS(u, visited);
        }
    }
    return count;
}

// CASE 5: BFS shortest path by number of edges + print path
void printPath(int parent[], int v) {
    if (v == -1) return;
    printPath(parent, parent[v]);
    cout << v << " ";
}

void bfsShortest(int src, int dest) {
    int dist[MAX], parent[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }
    int q[MAX];
    int front = 0, rear = 0;
    dist[src] = 0;
    q[rear++] = src;
    while (front < rear) {
        int u = q[front++];
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q[rear++] = v;
            }
        }
    }
    if (dist[dest] == -1) {
        cout << "No path from " << src << " to " << dest << endl;
        return;
    }
    cout << "Edges = " << dist[dest] << ", path: ";
    printPath(parent, dest);
    cout << endl;
}

// CASE 6: cycle in an UNDIRECTED graph (Lab 11)
bool cycleUndirected(int u, int parent, bool visited[]) {
    visited[u] = true;
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0) {
            if (!visited[v]) {
                if (cycleUndirected(v, u, visited)) return true;
            } else if (v != parent) {
                return true;
            }
        }
    }
    return false;
}

bool hasCycleUndirected() {
    bool visited[MAX] = {false};
    for (int u = 0; u < V; u++)
        if (!visited[u] && cycleUndirected(u, -1, visited)) return true;
    return false;
}

// CASE 7: cycle in a DIRECTED graph (slide #20, recStack)
bool cycleDirected(int u, bool visited[], bool recStack[]) {
    visited[u] = true;
    recStack[u] = true;
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0) {
            if (!visited[v]) {
                if (cycleDirected(v, visited, recStack)) return true;
            } else if (recStack[v]) {
                return true;
            }
        }
    }
    recStack[u] = false;
    return false;
}

bool hasCycleDirected() {
    bool visited[MAX] = {false};
    bool recStack[MAX] = {false};
    for (int u = 0; u < V; u++)
        if (!visited[u] && cycleDirected(u, visited, recStack)) return true;
    return false;
}

// CASE 8: topological sort with DFS + stack (tutorialspoint method)
void topoDFS(int u, bool visited[], int st[], int& top) {
    visited[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] != 0 && !visited[v]) topoDFS(v, visited, st, top);
    st[++top] = u;
}

void topoSortDFS() {
    bool visited[MAX] = {false};
    int st[MAX];
    int top = -1;
    for (int u = 0; u < V; u++)
        if (!visited[u]) topoDFS(u, visited, st, top);
    while (top >= 0) cout << st[top--] << " ";
    cout << endl;
}

// CASE 9: Dijkstra with path printing and unreachable vertices
void dijkstraPath(int src) {
    int dist[MAX], parent[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[src] = 0;
    for (int count = 0; count < V; count++) {
        int u = -1;
        for (int v = 0; v < V; v++)
            if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v;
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
        cout << i << ": ";
        if (dist[i] == INF) {
            cout << "unreachable" << endl;
        } else {
            cout << dist[i] << " via ";
            printPath(parent, i);
            cout << endl;
        }
    }
}

// CASE 10: Bellman-Ford (negative edges, negative cycle check)
struct Edge {
    int u, v, w;
};

void bellmanFord(Edge e[], int E, int src) {
    int dist[MAX];
    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[src] = 0;
    for (int pass = 1; pass <= V - 1; pass++) {
        bool changed = false;
        for (int i = 0; i < E; i++) {
            if (dist[e[i].u] != INF && dist[e[i].u] + e[i].w < dist[e[i].v]) {
                dist[e[i].v] = dist[e[i].u] + e[i].w;
                changed = true;
            }
        }
        if (!changed) break;
    }
    for (int i = 0; i < E; i++) {
        if (dist[e[i].u] != INF && dist[e[i].u] + e[i].w < dist[e[i].v]) {
            cout << "Negative cycle reachable from " << src << endl;
            return;
        }
    }
    for (int i = 0; i < V; i++) {
        cout << i << ": ";
        if (dist[i] == INF) cout << "INF ";
        else cout << dist[i] << " ";
    }
    cout << endl;
}

// CASE 11: Kruskal with path compression + union by rank, spanning forest
int par[MAX], rnk[MAX];

int findRoot(int x) {
    if (par[x] != x) par[x] = findRoot(par[x]);
    return par[x];
}

bool unite(int a, int b) {
    int ra = findRoot(a);
    int rb = findRoot(b);
    if (ra == rb) return false;
    if (rnk[ra] < rnk[rb]) {
        par[ra] = rb;
    } else if (rnk[ra] > rnk[rb]) {
        par[rb] = ra;
    } else {
        par[rb] = ra;
        rnk[ra]++;
    }
    return true;
}

void kruskalForest(Edge e[], int E) {
    for (int i = 1; i < E; i++) {
        Edge key = e[i];
        int j = i - 1;
        while (j >= 0 && e[j].w > key.w) {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = key;
    }
    for (int i = 0; i < V; i++) {
        par[i] = i;
        rnk[i] = 0;
    }
    int total = 0, taken = 0;
    for (int i = 0; i < E && taken < V - 1; i++) {
        if (unite(e[i].u, e[i].v)) {
            total += e[i].w;
            taken++;
        }
    }
    if (taken < V - 1) cout << "Graph not connected: spanning forest, ";
    cout << "edges " << taken << ", total " << total << endl;
}

// CASE 12: count islands in a grid (F22 Q7), 4 or 8 directions
const int R = 10, C = 10;

void sink(int g[R][C], int r, int c, int dirs) {
    if (r < 0 || r >= R || c < 0 || c >= C) return;
    if (g[r][c] != 1) return;
    g[r][c] = 2;
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    for (int k = 0; k < dirs; k++) sink(g, r + dr[k], c + dc[k], dirs);
}

int countIslands(int grid[R][C], int dirs) {
    int g[R][C];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            g[i][j] = grid[i][j];
    int count = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (g[i][j] == 1) {
                count++;
                sink(g, i, j, dirs);
            }
        }
    }
    return count;
}

// CASE 13: degrees
void degrees(bool directed) {
    for (int u = 0; u < V; u++) {
        int out = 0, in = 0;
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != 0) out++;
            if (adj[v][u] != 0) in++;
        }
        if (directed) cout << u << ": in " << in << ", out " << out << endl;
        else cout << u << ": degree " << out << endl;
    }
}

// CASE 14: BFS (level order) of a binary tree, queue and recursion only (F23 Q5)
struct TNode {
    int item;
    TNode* left;
    TNode* right;
    TNode(int x) {
        item = x;
        left = NULL;
        right = NULL;
    }
};

void bfsTreeQueue(TNode* r) {
    if (r == NULL) return;
    TNode* q[100];
    int front = 0, rear = 0;
    q[rear++] = r;
    while (front < rear) {
        TNode* cur = q[front++];
        cout << cur->item << " ";
        if (cur->left) q[rear++] = cur->left;
        if (cur->right) q[rear++] = cur->right;
    }
    cout << endl;
}

int treeHeight(TNode* r) {
    if (r == NULL) return 0;
    int lh = treeHeight(r->left);
    int rh = treeHeight(r->right);
    return 1 + (lh > rh ? lh : rh);
}

void printLevel(TNode* r, int level) {
    if (r == NULL) return;
    if (level == 1) {
        cout << r->item << " ";
    } else {
        printLevel(r->left, level - 1);
        printLevel(r->right, level - 1);
    }
}

void bfsTreeRecursive(TNode* r) {
    int h = treeHeight(r);
    for (int lvl = 1; lvl <= h; lvl++) printLevel(r, lvl);
    cout << endl;
}

void freeTree(TNode* r) {
    if (r == NULL) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

int main() {
    cout << "== CASE 1: bidirectional check ==" << endl;
    initGraph(3);
    addEdge(0, 1, 1, false);
    cout << (allBidirectional() ? "Yes" : "No") << endl;
    addEdge(1, 2, 1, true);
    cout << (allBidirectional() ? "Yes" : "No") << endl;

    cout << "== CASE 2/3: path exists, DFS with stack ==" << endl;
    initGraph(6);
    addEdge(0, 1, 1, false);
    addEdge(0, 2, 1, false);
    addEdge(1, 3, 1, false);
    addEdge(1, 4, 1, false);
    addEdge(2, 4, 1, false);
    addEdge(3, 5, 1, false);
    addEdge(4, 5, 1, false);
    cout << "0->5: " << (pathExists(0, 5) ? "yes" : "no") << endl;
    cout << "3->3 (same vertex): " << (pathExists(3, 3) ? "yes" : "no") << endl;
    cout << "DFS stack from 0: ";
    DFSstack(0);

    cout << "== CASE 4/5: components, BFS shortest path ==" << endl;
    initGraph(7);
    addEdge(0, 1, 1, false);
    addEdge(1, 2, 1, false);
    addEdge(0, 3, 1, false);
    addEdge(3, 2, 1, false);
    addEdge(4, 5, 1, false);
    cout << "Components = " << countComponents() << endl;
    bfsShortest(0, 2);
    bfsShortest(0, 5);

    cout << "== CASE 6: undirected cycle ==" << endl;
    initGraph(4);
    addEdge(0, 1, 1, false);
    addEdge(1, 2, 1, false);
    addEdge(2, 3, 1, false);
    cout << "path 0-1-2-3: " << (hasCycleUndirected() ? "cycle" : "no cycle") << endl;
    addEdge(3, 1, 1, false);
    cout << "add 3-1: " << (hasCycleUndirected() ? "cycle" : "no cycle") << endl;

    cout << "== CASE 7: directed cycle ==" << endl;
    initGraph(3);
    addEdge(0, 1, 1, true);
    addEdge(0, 2, 1, true);
    addEdge(1, 2, 1, true);
    cout << "0->1,0->2,1->2: " << (hasCycleDirected() ? "cycle" : "no cycle") << endl;
    cout << "same edges as undirected check: " << (hasCycleUndirected() ? "cycle" : "no cycle") << endl;
    addEdge(2, 0, 1, true);
    cout << "add 2->0: " << (hasCycleDirected() ? "cycle" : "no cycle") << endl;

    cout << "== CASE 8: topo DFS + stack (Lab 11 DAG) ==" << endl;
    initGraph(6);
    addEdge(5, 2, 1, true);
    addEdge(5, 0, 1, true);
    addEdge(4, 0, 1, true);
    addEdge(4, 1, 1, true);
    addEdge(2, 3, 1, true);
    addEdge(3, 1, 1, true);
    topoSortDFS();

    cout << "== CASE 9: Dijkstra path + unreachable ==" << endl;
    initGraph(5);
    addEdge(0, 1, 4, false);
    addEdge(0, 2, 1, false);
    addEdge(2, 1, 2, false);
    addEdge(1, 3, 5, false);
    dijkstraPath(0);

    cout << "== CASE 10: Bellman-Ford ==" << endl;
    initGraph(4);
    Edge e1[4] = {{0, 1, 4}, {0, 2, 5}, {2, 1, -3}, {1, 3, 2}};
    bellmanFord(e1, 4, 0);
    Edge e2[4] = {{0, 1, 1}, {1, 2, -1}, {2, 1, -1}, {2, 3, 1}};
    bellmanFord(e2, 4, 0);

    cout << "== CASE 11: Kruskal forest ==" << endl;
    initGraph(5);
    Edge e3[4] = {{0, 1, 3}, {1, 2, 1}, {0, 2, 2}, {3, 4, 7}};
    kruskalForest(e3, 4);

    cout << "== CASE 12: islands (F22 Q7 grid) ==" << endl;
    int grid[R][C] = {
        {1, 0, 1, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 1, 0, 1, 0, 1, 0, 0, 0},
        {1, 1, 1, 1, 0, 0, 1, 0, 0, 0},
        {1, 0, 0, 1, 0, 1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 0, 0, 1, 1, 1},
        {0, 1, 0, 1, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 1, 1, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 1, 1, 1, 0},
        {1, 0, 1, 0, 1, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 0, 0, 0, 1, 1, 1}};
    cout << "8 directions: " << countIslands(grid, 8) << endl;
    cout << "4 directions: " << countIslands(grid, 4) << endl;

    cout << "== CASE 13: degrees (directed) ==" << endl;
    initGraph(3);
    addEdge(0, 1, 1, true);
    addEdge(0, 2, 1, true);
    addEdge(2, 1, 1, true);
    degrees(true);

    cout << "== CASE 14: BFS of a binary tree ==" << endl;
    TNode* root = new TNode(1);
    root->left = new TNode(2);
    root->right = new TNode(3);
    root->left->left = new TNode(4);
    root->left->right = new TNode(5);
    root->right->right = new TNode(6);
    cout << "queue:     ";
    bfsTreeQueue(root);
    cout << "recursion: ";
    bfsTreeRecursive(root);
    cout << "empty tree: ";
    bfsTreeQueue(NULL);
    bfsTreeRecursive(NULL);
    freeTree(root);
    return 0;
}
