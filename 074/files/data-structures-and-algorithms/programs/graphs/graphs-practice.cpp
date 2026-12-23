#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const int INF = 9999;
int V;
int adj[MAX][MAX];

void initGraph(int n) {
    V = n;
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;
}

// ---------- C1: number of edges + degree of every vertex (undirected) ----------
int countEdges() {
    int sum = 0;
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            if (adj[i][j] != 0) sum++;
    return sum / 2;
}

// ---------- C2: matrix -> adjacency list (keep ascending order) ----------
struct Node {
    int vertex;
    Node* next;
};

void matrixToList(Node* head[]) {
    for (int u = 0; u < V; u++) {
        head[u] = NULL;
        for (int v = V - 1; v >= 0; v--) {
            if (adj[u][v] != 0) {
                Node* n = new Node;
                n->vertex = v;
                n->next = head[u];
                head[u] = n;
            }
        }
    }
}

void freeList(Node* head[]) {
    for (int u = 0; u < V; u++) {
        while (head[u] != NULL) {
            Node* t = head[u];
            head[u] = head[u]->next;
            delete t;
        }
    }
}

// ---------- C3: fewest steps from (0,0) to (n-1,n-1) in a grid, BFS ----------
const int N = 5;
int gridSteps(int g[N][N]) {
    if (g[0][0] == 0 || g[N - 1][N - 1] == 0) return -1;
    int dist[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            dist[i][j] = -1;
    int qr[N * N], qc[N * N];
    int front = 0, rear = 0;
    dist[0][0] = 0;
    qr[rear] = 0;
    qc[rear] = 0;
    rear++;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    while (front < rear) {
        int r = qr[front], c = qc[front];
        front++;
        if (r == N - 1 && c == N - 1) return dist[r][c];
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nr < N && nc >= 0 && nc < N && g[nr][nc] == 1 && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                qr[rear] = nr;
                qc[rear] = nc;
                rear++;
            }
        }
    }
    return -1;
}

// ---------- C4: is the undirected graph a tree? ----------
bool cyc(int u, int parent, bool vis[]) {
    vis[u] = true;
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0) {
            if (!vis[v]) {
                if (cyc(v, u, vis)) return true;
            } else if (v != parent) {
                return true;
            }
        }
    }
    return false;
}

bool isTree() {
    bool vis[MAX] = {false};
    if (cyc(0, -1, vis)) return false;
    for (int i = 0; i < V; i++)
        if (!vis[i]) return false;
    return true;
}

// ---------- C5: print ALL simple paths from src to dest (DFS + backtracking) ----------
void allPaths(int u, int dest, bool onPath[], int path[], int len, int& count) {
    path[len] = u;
    len++;
    if (u == dest) {
        count++;
        for (int i = 0; i < len; i++) cout << path[i] << " ";
        cout << endl;
        return;
    }
    onPath[u] = true;
    for (int v = 0; v < V; v++) {
        if (adj[u][v] != 0 && !onPath[v]) allPaths(v, dest, onPath, path, len, count);
    }
    onPath[u] = false;
}

// ---------- C6: is every vertex reachable from src in a directed graph? and which aren't ----------
void reach(int u, bool vis[]) {
    vis[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] != 0 && !vis[v]) reach(v, vis);
}

void unreachable(int src) {
    bool vis[MAX] = {false};
    reach(src, vis);
    bool all = true;
    for (int i = 0; i < V; i++) {
        if (!vis[i]) {
            cout << i << " ";
            all = false;
        }
    }
    if (all) cout << "none";
    cout << endl;
}

// ---------- tracing helpers for the dry-run questions ----------
string nm = "ABCDEFG";

void bfsOrder(int s) {
    bool vis[MAX] = {false};
    int q[MAX], f = 0, r = 0;
    vis[s] = true;
    q[r++] = s;
    while (f < r) {
        int u = q[f++];
        cout << nm[u] << " ";
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !vis[v]) {
                vis[v] = true;
                q[r++] = v;
            }
    }
    cout << endl;
}

void dfsRec(int u, bool vis[]) {
    vis[u] = true;
    cout << nm[u] << " ";
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !vis[v]) dfsRec(v, vis);
}

void dijkstraTable(int s) {
    int d[MAX], p[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        d[i] = INF;
        p[i] = -1;
        done[i] = false;
    }
    d[s] = 0;
    for (int it = 0; it < V; it++) {
        int u = -1;
        for (int v = 0; v < V; v++)
            if (!done[v] && (u == -1 || d[v] < d[u])) u = v;
        if (d[u] == INF) break;
        done[u] = true;
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !done[v] && d[u] + adj[u][v] < d[v]) {
                d[v] = d[u] + adj[u][v];
                p[v] = u;
            }
        cout << "pick " << nm[u] << ": ";
        for (int i = 0; i < V; i++) {
            if (d[i] == INF) cout << nm[i] << "=inf ";
            else cout << nm[i] << "=" << d[i] << (done[i] ? "* " : " ");
        }
        cout << endl;
    }
    for (int i = 0; i < V; i++) cout << nm[i] << "<-" << (p[i] == -1 ? '-' : nm[p[i]]) << " ";
    cout << endl;
}

int main() {
    cout << "== D1: BFS and DFS from A ==" << endl;
    initGraph(6);
    int e1[7][2] = {{0,1},{0,2},{1,3},{2,3},{2,4},{3,5},{4,5}};
    for (int i = 0; i < 7; i++) {
        adj[e1[i][0]][e1[i][1]] = 1;
        adj[e1[i][1]][e1[i][0]] = 1;
    }
    cout << "BFS: ";
    bfsOrder(0);
    bool vis[MAX] = {false};
    cout << "DFS: ";
    dfsRec(0, vis);
    cout << endl;
    cout << "C1 edges = " << countEdges() << endl;
    Node* head[MAX];
    matrixToList(head);
    cout << "C2 list of C: ";
    for (Node* t = head[2]; t; t = t->next) cout << t->vertex << " ";
    cout << endl;
    freeList(head);
    cout << "C4 is tree? " << (isTree() ? "yes" : "no") << endl;
    cout << "C5 all paths 0 -> 5:" << endl;
    bool onPath[MAX] = {false};
    int path[MAX], cnt = 0;
    allPaths(0, 5, onPath, path, 0, cnt);
    cout << "count = " << cnt << endl;

    cout << "== D2: Dijkstra from A (directed) ==" << endl;
    initGraph(6);
    adj[0][1] = 10;
    adj[0][2] = 3;
    adj[2][1] = 4;
    adj[1][3] = 2;
    adj[2][3] = 8;
    adj[2][4] = 2;
    adj[4][3] = 5;
    adj[3][5] = 1;
    adj[4][5] = 9;
    dijkstraTable(0);
    cout << "C6 unreachable from D: ";
    unreachable(3);
    cout << "C6 unreachable from A: ";
    unreachable(0);

    cout << "== D5: Dijkstra wrong with a negative edge ==" << endl;
    initGraph(3);
    adj[0][1] = 2;
    adj[0][2] = 5;
    adj[2][1] = -4;
    dijkstraTable(0);

    cout << "== C3: grid steps ==" << endl;
    int g[N][N] = {
        {1, 1, 0, 1, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 1},
        {1, 1, 1, 0, 1}};
    cout << "steps = " << gridSteps(g) << endl;
    g[3][4] = 0;
    cout << "after blocking (3,4): " << gridSteps(g) << endl;

    cout << "== C4: a real tree ==" << endl;
    initGraph(4);
    adj[0][1] = adj[1][0] = 1;
    adj[1][2] = adj[2][1] = 1;
    adj[1][3] = adj[3][1] = 1;
    cout << "is tree? " << (isTree() ? "yes" : "no") << endl;
    adj[2][3] = adj[3][2] = 1;
    cout << "add 2-3: " << (isTree() ? "yes" : "no") << endl;
    initGraph(4);
    adj[0][1] = adj[1][0] = 1;
    adj[2][3] = adj[3][2] = 1;
    cout << "two pieces: " << (isTree() ? "yes" : "no") << endl;
    return 0;
}
