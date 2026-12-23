#include <iostream>
#include <string>
using namespace std;
const int INF = 9999;
int V, adj[10][10];
string L;
void setG(int n, string l) { V = n; L = l; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) adj[i][j] = 0; }
void und(char a, char b, int w) { int u = L.find(a), v = L.find(b); adj[u][v] = adj[v][u] = w; }
void dir(char a, char b, int w) { adj[L.find(a)][L.find(b)] = w; }
void prim(int s) {
    int key[10], par[10]; bool in[10];
    for (int i = 0; i < V; i++) { key[i] = INF; par[i] = -1; in[i] = false; }
    key[s] = 0; int t = 0;
    cout << "order: ";
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++) if (!in[i] && (u == -1 || key[i] < key[u])) u = i;
        in[u] = true; t += key[u];
        if (par[u] != -1) cout << L[par[u]] << L[u] << "(" << key[u] << ") ";
        for (int v = 0; v < V; v++) if (adj[u][v] && !in[v] && adj[u][v] < key[v]) { key[v] = adj[u][v]; par[v] = u; }
    }
    cout << " total " << t << endl;
}
void dijk(int s) {
    int d[10], par[10]; bool done[10];
    for (int i = 0; i < V; i++) { d[i] = INF; par[i] = -1; done[i] = false; }
    d[s] = 0; cout << "pick order: ";
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++) if (!done[i] && (u == -1 || d[i] < d[u])) u = i;
        if (d[u] == INF) break;
        done[u] = true; cout << L[u] << " ";
        for (int v = 0; v < V; v++) if (adj[u][v] && !done[v] && d[u] + adj[u][v] < d[v]) { d[v] = d[u] + adj[u][v]; par[v] = u; }
    }
    cout << endl;
    for (int i = 0; i < V; i++) { cout << L[i] << "="; if (d[i] == INF) cout << "inf"; else cout << d[i]; cout << "(" << (par[i] == -1 ? '-' : L[par[i]]) << ") "; }
    cout << endl;
}
int main() {
    cout << "P1 Prim from E on G1: "; setG(6, "ABCDEF");
    und('A','B',6); und('A','C',1); und('A','D',5); und('B','C',5); und('B','E',3);
    und('C','D',5); und('C','E',6); und('C','F',4); und('D','F',2); und('E','F',6);
    prim(4);
    cout << "P2 Dijkstra from T on G2: "; setG(5, "STXYZ");
    dir('S','T',10); dir('S','Y',5); dir('T','X',1); dir('T','Y',2); dir('X','Z',4);
    dir('Y','T',3); dir('Y','X',9); dir('Y','Z',2); dir('Z','S',7); dir('Z','X',6);
    dijk(1);
    cout << "P3 graph: AB 4, AC 3, BC 2, BD 5, CD 7, CE 6, DE 1, DF 4, EF 8" << endl;
    setG(6, "ABCDEF");
    und('A','B',4); und('A','C',3); und('B','C',2); und('B','D',5); und('C','D',7);
    und('C','E',6); und('D','E',1); und('D','F',4); und('E','F',8);
    cout << "  Prim from A: "; prim(0);
    cout << "  Dijkstra from A: "; dijk(0);
    cout << "P4 directed with unreachable: A->B 2, B->C 3, A->C 7, D->A 1" << endl;
    setG(4, "ABCD"); dir('A','B',2); dir('B','C',3); dir('A','C',7); dir('D','A',1);
    cout << "  Dijkstra from A: "; dijk(0);
    return 0;
}
