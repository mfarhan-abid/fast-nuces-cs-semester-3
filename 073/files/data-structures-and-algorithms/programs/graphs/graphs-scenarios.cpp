#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const int INF = 9999;

// ============ PART A: graph with NAMES + adjacency LIST ============
struct Node {
    int vertex;
    int weight;
    Node* next;
};

int V = 0;
string names[MAX];
Node* head[MAX];

int findCity(string s) {
    for (int i = 0; i < V; i++)
        if (names[i] == s) return i;
    return -1;
}

int addCity(string s) {
    int id = findCity(s);
    if (id != -1) return id;
    names[V] = s;
    head[V] = NULL;
    V++;
    return V - 1;
}

void insertFront(int u, int v, int w) {
    Node* n = new Node;
    n->vertex = v;
    n->weight = w;
    n->next = head[u];
    head[u] = n;
}

void addRoad(string a, string b, int w, bool directed) {
    int u = addCity(a);
    int v = addCity(b);
    insertFront(u, v, w);
    if (!directed) insertFront(v, u, w);
}

void clearGraph() {
    for (int u = 0; u < V; u++) {
        Node* cur = head[u];
        while (cur != NULL) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head[u] = NULL;
    }
    V = 0;
}

void bfsList(int s) {
    bool visited[MAX] = {false};
    int q[MAX], front = 0, rear = 0;
    visited[s] = true;
    q[rear++] = s;
    while (front < rear) {
        int u = q[front++];
        cout << names[u] << " ";
        for (Node* p = head[u]; p != NULL; p = p->next) {
            if (!visited[p->vertex]) {
                visited[p->vertex] = true;
                q[rear++] = p->vertex;
            }
        }
    }
    cout << endl;
}

void dfsList(int u, bool visited[]) {
    visited[u] = true;
    cout << names[u] << " ";
    for (Node* p = head[u]; p != NULL; p = p->next)
        if (!visited[p->vertex]) dfsList(p->vertex, visited);
}

void printRoute(int parent[], int v) {
    if (parent[v] != -1) {
        printRoute(parent, parent[v]);
        cout << " -> ";
    }
    cout << names[v];
}

// S1: shortest route between two cities (Dijkstra on a list)
void shortestRoute(string from, string to) {
    int s = findCity(from), t = findCity(to);
    if (s == -1 || t == -1) {
        cout << "Unknown city" << endl;
        return;
    }
    int dist[MAX], parent[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }
    dist[s] = 0;
    for (int count = 0; count < V; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = true;
        for (Node* p = head[u]; p != NULL; p = p->next) {
            int v = p->vertex;
            if (!done[v] && dist[u] + p->weight < dist[v]) {
                dist[v] = dist[u] + p->weight;
                parent[v] = u;
            }
        }
    }
    if (dist[t] == INF) {
        cout << "No route from " << from << " to " << to << endl;
        return;
    }
    cout << "Route: ";
    printRoute(parent, t);
    cout << " | total " << dist[t] << endl;
}

// S2: cable network at minimum cost (Prim on a list)
void cheapestNetwork() {
    int key[MAX], parent[MAX];
    bool in[MAX];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        parent[i] = -1;
        in[i] = false;
    }
    key[0] = 0;
    int total = 0;
    for (int count = 0; count < V; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!in[i] && (u == -1 || key[i] < key[u])) u = i;
        if (key[u] == INF) {
            cout << names[u] << " cannot be connected" << endl;
            return;
        }
        in[u] = true;
        total += key[u];
        if (parent[u] != -1) cout << names[parent[u]] << " - " << names[u] << " (" << key[u] << ")" << endl;
        for (Node* p = head[u]; p != NULL; p = p->next) {
            int v = p->vertex;
            if (!in[v] && p->weight < key[v]) {
                key[v] = p->weight;
                parent[v] = u;
            }
        }
    }
    cout << "Total cost = " << total << endl;
}

// S4: course order + number of semesters (Kahn, level by level)
void courseOrder() {
    int indeg[MAX] = {0};
    for (int u = 0; u < V; u++)
        for (Node* p = head[u]; p != NULL; p = p->next) indeg[p->vertex]++;
    int q[MAX], front = 0, rear = 0;
    for (int u = 0; u < V; u++)
        if (indeg[u] == 0) q[rear++] = u;
    int done = 0, semester = 0;
    while (front < rear) {
        semester++;
        int levelEnd = rear;
        cout << "Semester " << semester << ": ";
        while (front < levelEnd) {
            int u = q[front++];
            cout << names[u] << " ";
            done++;
            for (Node* p = head[u]; p != NULL; p = p->next) {
                indeg[p->vertex]--;
                if (indeg[p->vertex] == 0) q[rear++] = p->vertex;
            }
        }
        cout << endl;
    }
    if (done != V) cout << "Impossible: circular prerequisites" << endl;
}

// S5: everyone within k connections (BFS with levels)
void withinK(string person, int k) {
    int s = findCity(person);
    int dist[MAX];
    for (int i = 0; i < V; i++) dist[i] = -1;
    int q[MAX], front = 0, rear = 0;
    dist[s] = 0;
    q[rear++] = s;
    while (front < rear) {
        int u = q[front++];
        if (dist[u] == k) continue;
        for (Node* p = head[u]; p != NULL; p = p->next) {
            if (dist[p->vertex] == -1) {
                dist[p->vertex] = dist[u] + 1;
                q[rear++] = p->vertex;
            }
        }
    }
    for (int i = 0; i < V; i++)
        if (i != s && dist[i] != -1) cout << names[i] << "(" << dist[i] << ") ";
    cout << endl;
}

// S8: can people be split into two groups with no edge inside a group? (bipartite, BFS colouring)
bool twoGroups() {
    int color[MAX];
    for (int i = 0; i < V; i++) color[i] = -1;
    for (int start = 0; start < V; start++) {
        if (color[start] != -1) continue;
        int q[MAX], front = 0, rear = 0;
        color[start] = 0;
        q[rear++] = start;
        while (front < rear) {
            int u = q[front++];
            for (Node* p = head[u]; p != NULL; p = p->next) {
                int v = p->vertex;
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    q[rear++] = v;
                } else if (color[v] == color[u]) {
                    return false;
                }
            }
        }
    }
    return true;
}

// ============ PART B: matrix scenarios ============
int M;
int adj[MAX][MAX];

void initM(int n) {
    M = n;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++) adj[i][j] = 0;
}

void reachDFS(int u, bool vis[], bool reverse) {
    vis[u] = true;
    for (int v = 0; v < M; v++) {
        int edge = reverse ? adj[v][u] : adj[u][v];
        if (edge != 0 && !vis[v]) reachDFS(v, vis, reverse);
    }
}

// S6: minimum new roads so every town is connected = components - 1
int roadsNeeded() {
    bool vis[MAX] = {false};
    int comps = 0;
    for (int u = 0; u < M; u++) {
        if (!vis[u]) {
            comps++;
            reachDFS(u, vis, false);
        }
    }
    return comps - 1;
}

// S7: one-way roads: can every town reach every other? (strongly connected)
bool everyoneReachesEveryone() {
    bool vis[MAX] = {false};
    reachDFS(0, vis, false);
    for (int i = 0; i < M; i++)
        if (!vis[i]) return false;
    bool back[MAX] = {false};
    reachDFS(0, back, true);
    for (int i = 0; i < M; i++)
        if (!back[i]) return false;
    return true;
}

// S10: distance from every town to its NEAREST hospital (multi-source BFS)
void nearestHospital(int hospitals[], int h) {
    int dist[MAX];
    for (int i = 0; i < M; i++) dist[i] = -1;
    int q[MAX], front = 0, rear = 0;
    for (int i = 0; i < h; i++) {
        dist[hospitals[i]] = 0;
        q[rear++] = hospitals[i];
    }
    while (front < rear) {
        int u = q[front++];
        for (int v = 0; v < M; v++) {
            if (adj[u][v] != 0 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q[rear++] = v;
            }
        }
    }
    for (int i = 0; i < M; i++) cout << i << ":" << dist[i] << " ";
    cout << endl;
}

// ============ PART C: edge-list Kruskal scenarios ============
struct Edge {
    int u, v, w;
};

int par[MAX];
int findSet(int x) {
    while (par[x] != x) x = par[x];
    return x;
}

void sortEdges(Edge e[], int E, bool descending) {
    for (int i = 1; i < E; i++) {
        Edge key = e[i];
        int j = i - 1;
        while (j >= 0 && (descending ? e[j].w < key.w : e[j].w > key.w)) {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = key;
    }
}

// S3: some cables already exist (free); add cheapest new cables to connect all
// S9: most reliable network = MAXIMUM spanning tree (sort descending)
int kruskalScenario(int n, Edge e[], int E, Edge built[], int B, bool maximum) {
    for (int i = 0; i < n; i++) par[i] = i;
    int taken = 0;
    for (int i = 0; i < B; i++) {
        int a = findSet(built[i].u), b = findSet(built[i].v);
        if (a != b) {
            par[a] = b;
            taken++;
        }
    }
    sortEdges(e, E, maximum);
    int total = 0;
    for (int i = 0; i < E && taken < n - 1; i++) {
        int a = findSet(e[i].u), b = findSet(e[i].v);
        if (a != b) {
            par[a] = b;
            taken++;
            total += e[i].w;
            cout << e[i].u << "-" << e[i].v << "(" << e[i].w << ") ";
        }
    }
    cout << endl;
    if (taken < n - 1) return -1;
    return total;
}

int main() {
    cout << "== S1: shortest route (Dijkstra, names, list) ==" << endl;
    addRoad("Karachi", "Hyderabad", 160, false);
    addRoad("Karachi", "Thatta", 100, false);
    addRoad("Thatta", "Hyderabad", 110, false);
    addRoad("Hyderabad", "Sukkur", 330, false);
    addRoad("Hyderabad", "Nawabshah", 120, false);
    addRoad("Nawabshah", "Sukkur", 180, false);
    addCity("Gwadar");
    shortestRoute("Karachi", "Sukkur");
    shortestRoute("Karachi", "Karachi");
    shortestRoute("Karachi", "Gwadar");
    shortestRoute("Karachi", "Lahore");

    cout << "== BFS / DFS on the list (front insertion!) ==" << endl;
    cout << "BFS: ";
    bfsList(0);
    bool vis[MAX] = {false};
    cout << "DFS: ";
    dfsList(0, vis);
    cout << endl;

    cout << "== S2: cheapest cable network (Prim) ==" << endl;
    cheapestNetwork();
    clearGraph();
    addRoad("A", "B", 3, false);
    addRoad("B", "C", 1, false);
    addRoad("A", "C", 2, false);
    addCity("D");
    cheapestNetwork();
    clearGraph();

    cout << "== S4: course order by semester (Kahn levels) ==" << endl;
    addRoad("PF", "OOP", 1, true);
    addRoad("OOP", "DS", 1, true);
    addRoad("DM", "DS", 1, true);
    addRoad("DS", "Algo", 1, true);
    addRoad("DM", "TOA", 1, true);
    courseOrder();
    addRoad("Algo", "OOP", 1, true);
    courseOrder();
    clearGraph();

    cout << "== S5: friends within 2 connections ==" << endl;
    addRoad("Ali", "Sara", 1, false);
    addRoad("Sara", "Omar", 1, false);
    addRoad("Omar", "Zain", 1, false);
    addRoad("Ali", "Hina", 1, false);
    withinK("Ali", 2);

    cout << "== S8: two groups (bipartite) ==" << endl;
    cout << (twoGroups() ? "possible" : "impossible") << endl;
    addRoad("Ali", "Omar", 1, false);
    cout << "after Ali-Omar: " << (twoGroups() ? "possible" : "impossible") << endl;
    clearGraph();

    cout << "== S6: new roads needed ==" << endl;
    initM(6);
    adj[0][1] = adj[1][0] = 1;
    adj[2][3] = adj[3][2] = 1;
    cout << "towns 0-1, 2-3, 4, 5 -> " << roadsNeeded() << " roads" << endl;

    cout << "== S7: one-way roads, all reach all? ==" << endl;
    initM(3);
    adj[0][1] = 1;
    adj[1][2] = 1;
    cout << "0->1->2: " << (everyoneReachesEveryone() ? "yes" : "no") << endl;
    adj[2][0] = 1;
    cout << "add 2->0: " << (everyoneReachesEveryone() ? "yes" : "no") << endl;

    cout << "== S10: nearest hospital (multi-source BFS) ==" << endl;
    initM(7);
    int roads[6][2] = {{0,1},{1,2},{2,3},{3,4},{4,5},{5,6}};
    for (int i = 0; i < 6; i++) adj[roads[i][0]][roads[i][1]] = adj[roads[i][1]][roads[i][0]] = 1;
    int hosp[2] = {0, 5};
    nearestHospital(hosp, 2);

    cout << "== S3: some cables already built ==" << endl;
    Edge e[5] = {{0,1,4},{1,2,2},{2,3,5},{0,3,1},{1,3,3}};
    Edge built[1] = {{1,2,0}};
    int r = kruskalScenario(4, e, 5, built, 1, false);
    cout << "extra cost = " << r << endl;

    cout << "== S9: most reliable network (MAX spanning tree) ==" << endl;
    Edge e2[5] = {{0,1,4},{1,2,2},{2,3,5},{0,3,1},{1,3,3}};
    r = kruskalScenario(4, e2, 5, built, 0, true);
    cout << "max total = " << r << endl;

    cout << "== S3 when impossible ==" << endl;
    Edge e3[1] = {{0,1,4}};
    r = kruskalScenario(3, e3, 1, built, 0, false);
    cout << "result = " << r << endl;
    return 0;
}
