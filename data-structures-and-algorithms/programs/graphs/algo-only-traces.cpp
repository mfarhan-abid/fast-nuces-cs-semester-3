#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const int INF = 9999;
int V;
int adj[MAX][MAX];
string L;

string s(int x) {
    if (x == INF) return "inf";
    return to_string(x);
}

string nm(int i) {
    if (i < 0) return "-";
    return L.substr(i, 1);
}

void setGraph(int n, string labels) {
    V = n;
    L = labels;
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++) adj[i][j] = 0;
}

void und(char a, char b, int w) {
    int u = L.find(a), v = L.find(b);
    adj[u][v] = adj[v][u] = w;
}

void dir(char a, char b, int w) {
    adj[L.find(a)][L.find(b)] = w;
}

void header() {
    cout << "step | pick |";
    for (int i = 0; i < V; i++) cout << " " << nm(i) << "\t";
    cout << endl;
}

void primTable(int start) {
    int key[MAX], par[MAX];
    bool in[MAX];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        par[i] = -1;
        in[i] = false;
    }
    key[start] = 0;
    cout << "init |  -   |";
    for (int i = 0; i < V; i++) cout << " " << s(key[i]) << "/" << nm(par[i]) << "\t";
    cout << endl;
    int total = 0;
    for (int step = 1; step <= V; step++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!in[i] && (u == -1 || key[i] < key[u])) u = i;
        in[u] = true;
        total += key[u];
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !in[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                par[v] = u;
            }
        cout << "  " << step << "  |  " << nm(u) << "   |";
        for (int i = 0; i < V; i++) {
            if (in[i]) cout << " *" << s(key[i]) << "/" << nm(par[i]) << "\t";
            else cout << " " << s(key[i]) << "/" << nm(par[i]) << "\t";
        }
        cout << endl;
    }
    cout << "MST edges: ";
    for (int i = 0; i < V; i++)
        if (par[i] != -1) cout << nm(par[i]) << nm(i) << "(" << adj[par[i]][i] << ") ";
    cout << " total " << total << endl;
}

int p[MAX];
int findSet(int x) {
    while (p[x] != x) x = p[x];
    return x;
}

void kruskalTable() {
    int eu[50], ev[50], ew[50], E = 0;
    for (int u = 0; u < V; u++)
        for (int v = u + 1; v < V; v++)
            if (adj[u][v]) {
                eu[E] = u;
                ev[E] = v;
                ew[E] = adj[u][v];
                E++;
            }
    for (int i = 1; i < E; i++) {
        int a = eu[i], b = ev[i], w = ew[i], j = i - 1;
        while (j >= 0 && ew[j] > w) {
            eu[j + 1] = eu[j];
            ev[j + 1] = ev[j];
            ew[j + 1] = ew[j];
            j--;
        }
        eu[j + 1] = a;
        ev[j + 1] = b;
        ew[j + 1] = w;
    }
    cout << "sorted: ";
    for (int i = 0; i < E; i++) cout << nm(eu[i]) << nm(ev[i]) << "(" << ew[i] << ") ";
    cout << endl;
    for (int i = 0; i < V; i++) p[i] = i;
    int taken = 0, total = 0;
    for (int i = 0; i < E; i++) {
        cout << nm(eu[i]) << nm(ev[i]) << "(" << ew[i] << "): ";
        if (taken == V - 1) {
            cout << "stop, V-1 edges already" << endl;
            continue;
        }
        int a = findSet(eu[i]), b = findSet(ev[i]);
        if (a == b) {
            cout << "REJECT, find(" << nm(eu[i]) << ")=find(" << nm(ev[i]) << ")=" << nm(a) << endl;
            continue;
        }
        p[a] = b;
        taken++;
        total += ew[i];
        cout << "TAKE, parent[" << nm(a) << "]=" << nm(b) << "   parent[]: ";
        for (int k = 0; k < V; k++) cout << nm(p[k]);
        cout << endl;
    }
    cout << "total " << total << endl;
}

void printPath(int par[], int v) {
    if (par[v] != -1) {
        printPath(par, par[v]);
        cout << "->";
    }
    cout << nm(v);
}

void dijkstraTable(int src) {
    int d[MAX], par[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        d[i] = INF;
        par[i] = -1;
        done[i] = false;
    }
    d[src] = 0;
    header();
    cout << "init |  -   |";
    for (int i = 0; i < V; i++) cout << " " << s(d[i]) << "/" << nm(par[i]) << "\t";
    cout << endl;
    for (int step = 1; step <= V; step++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || d[i] < d[u])) u = i;
        if (d[u] == INF) break;
        done[u] = true;
        string upd = "";
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !done[v] && d[u] + adj[u][v] < d[v]) {
                upd += nm(v) + "=" + to_string(d[u]) + "+" + to_string(adj[u][v]) + "=" + to_string(d[u] + adj[u][v]) + " ";
                d[v] = d[u] + adj[u][v];
                par[v] = u;
            }
        cout << "  " << step << "  |  " << nm(u) << "   |";
        for (int i = 0; i < V; i++) {
            if (done[i]) cout << " *" << s(d[i]) << "/" << nm(par[i]) << "\t";
            else cout << " " << s(d[i]) << "/" << nm(par[i]) << "\t";
        }
        cout << "  " << upd << endl;
    }
    for (int i = 0; i < V; i++) {
        cout << nm(i) << ": " << s(d[i]) << "  path ";
        if (d[i] == INF) cout << "none";
        else printPath(par, i);
        cout << endl;
    }
}

int main() {
    cout << "########## G1 (undirected, 6 vertices) ##########" << endl;
    setGraph(6, "ABCDEF");
    und('A','B',6); und('A','C',1); und('A','D',5); und('B','C',5); und('B','E',3);
    und('C','D',5); und('C','E',6); und('C','F',4); und('D','F',2); und('E','F',6);
    cout << "--- Prim from A (cell = key/parent, * = in MST) ---" << endl;
    header();
    primTable(0);
    cout << "--- Prim from D ---" << endl;
    header();
    primTable(3);
    cout << "--- Kruskal ---" << endl;
    kruskalTable();
    cout << "--- Dijkstra from A on G1 ---" << endl;
    dijkstraTable(0);

    cout << endl << "########## G2 (directed, CLRS: S T X Y Z) ##########" << endl;
    setGraph(5, "STXYZ");
    dir('S','T',10); dir('S','Y',5); dir('T','X',1); dir('T','Y',2); dir('X','Z',4);
    dir('Y','T',3); dir('Y','X',9); dir('Y','Z',2); dir('Z','S',7); dir('Z','X',6);
    dijkstraTable(0);

    cout << endl << "########## G3 (given as a matrix, with an unreachable vertex) ##########" << endl;
    setGraph(5, "01234");
    int m[5][5] = {{0,2,0,6,0},{2,0,3,8,5},{0,3,0,0,7},{6,8,0,0,9},{0,5,7,9,0}};
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) adj[i][j] = m[i][j];
    cout << "--- Prim from 0 ---" << endl;
    header();
    primTable(0);
    cout << "--- Kruskal ---" << endl;
    kruskalTable();
    cout << "--- Dijkstra from 0 ---" << endl;
    dijkstraTable(0);
    return 0;
}
