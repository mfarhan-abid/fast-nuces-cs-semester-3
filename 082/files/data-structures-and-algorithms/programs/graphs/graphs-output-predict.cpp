#include <iostream>
using namespace std;

const int MAX = 10;
const int INF = 9999;
int V;
int adj[MAX][MAX];

struct Node {
    int vertex;
    Node* next;
};
Node* head[MAX];

void reset(int n) {
    V = n;
    for (int i = 0; i < V; i++) {
        head[i] = NULL;
        for (int j = 0; j < V; j++) adj[i][j] = 0;
    }
}

void addU(int u, int v) {
    adj[u][v] = adj[v][u] = 1;
    Node* a = new Node;
    a->vertex = v;
    a->next = head[u];
    head[u] = a;
    Node* b = new Node;
    b->vertex = u;
    b->next = head[v];
    head[v] = b;
}

void freeAll() {
    for (int i = 0; i < V; i++) {
        while (head[i]) {
            Node* t = head[i];
            head[i] = t->next;
            delete t;
        }
    }
}

// OP1: BFS on a list built by front insertion
void op1() {
    bool vis[MAX] = {false};
    int q[MAX], f = 0, r = 0;
    vis[0] = true;
    q[r++] = 0;
    while (f < r) {
        int u = q[f++];
        cout << u << " ";
        for (Node* p = head[u]; p; p = p->next)
            if (!vis[p->vertex]) {
                vis[p->vertex] = true;
                q[r++] = p->vertex;
            }
    }
    cout << endl;
}

// OP2 (buggy): visited marked when DEQUEUED, no check before printing
void op2() {
    bool vis[MAX] = {false};
    int q[50], f = 0, r = 0;
    q[r++] = 0;
    while (f < r) {
        int u = q[f++];
        vis[u] = true;
        cout << u << " ";
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !vis[v]) q[r++] = v;
    }
    cout << endl;
}

// OP3: print AFTER the recursive calls
void op3(int u, bool vis[]) {
    vis[u] = true;
    for (int v = 0; v < V; v++)
        if (adj[u][v] && !vis[v]) op3(v, vis);
    cout << u << " ";
}

// OP4: Kahn with a STACK instead of a queue
void op4() {
    int indeg[MAX] = {0};
    for (int u = 0; u < V; u++)
        for (int v = 0; v < V; v++)
            if (adj[u][v]) indeg[v]++;
    int st[MAX], top = -1;
    for (int u = 0; u < V; u++)
        if (indeg[u] == 0) st[++top] = u;
    while (top >= 0) {
        int u = st[top--];
        cout << u << " ";
        for (int v = 0; v < V; v++)
            if (adj[u][v]) {
                indeg[v]--;
                if (indeg[v] == 0) st[++top] = v;
            }
    }
    cout << endl;
}

// OP5: mystery function
int op5() {
    int c = 0;
    for (int u = 0; u < V; u++) {
        int d = 0;
        for (int v = 0; v < V; v++)
            if (adj[u][v]) d++;
        if (d % 2 == 1) c++;
    }
    return c;
}

// OP6: Dijkstra printing dist after each pick
void op6(int s) {
    int d[MAX];
    bool done[MAX];
    for (int i = 0; i < V; i++) {
        d[i] = INF;
        done[i] = false;
    }
    d[s] = 0;
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!done[i] && (u == -1 || d[i] < d[u])) u = i;
        done[u] = true;
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !done[v] && d[u] + adj[u][v] < d[v]) d[v] = d[u] + adj[u][v];
        cout << u << ": ";
        for (int i = 0; i < V; i++) {
            if (d[i] == INF) cout << "- ";
            else cout << d[i] << " ";
        }
        cout << endl;
    }
}

// OP7: Prim parent array
void op7() {
    int key[MAX], par[MAX];
    bool in[MAX];
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        par[i] = -1;
        in[i] = false;
    }
    key[0] = 0;
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!in[i] && (u == -1 || key[i] < key[u])) u = i;
        in[u] = true;
        for (int v = 0; v < V; v++)
            if (adj[u][v] && !in[v] && adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                par[v] = u;
            }
    }
    for (int i = 0; i < V; i++) cout << par[i] << " ";
    cout << endl;
}

// OP8: union-find parent array after unions
int p8[MAX];
int find8(int x) {
    while (p8[x] != x) x = p8[x];
    return x;
}

void op8() {
    for (int i = 0; i < 6; i++) p8[i] = i;
    int pairs[5][2] = {{0,1},{2,3},{1,3},{4,5},{0,2}};
    for (int i = 0; i < 5; i++) {
        int a = find8(pairs[i][0]), b = find8(pairs[i][1]);
        if (a != b) p8[a] = b;
        else cout << "(" << pairs[i][0] << "," << pairs[i][1] << ") skipped ";
    }
    cout << endl;
    for (int i = 0; i < 6; i++) cout << p8[i] << " ";
    cout << endl;
}

int main() {
    cout << "OP1: ";
    reset(5);
    addU(0, 1);
    addU(0, 2);
    addU(0, 3);
    addU(1, 4);
    addU(2, 4);
    op1();
    cout << "OP2: ";
    op2();
    cout << "OP3: ";
    bool vis[MAX] = {false};
    op3(0, vis);
    cout << endl;
    cout << "OP5: " << op5() << endl;
    freeAll();

    cout << "OP4: ";
    reset(6);
    adj[5][2] = adj[5][0] = adj[4][0] = adj[4][1] = adj[2][3] = adj[3][1] = 1;
    op4();

    cout << "OP6:" << endl;
    reset(4);
    adj[0][1] = 5;
    adj[0][2] = 1;
    adj[2][1] = 2;
    adj[1][3] = 1;
    adj[2][3] = 7;
    op6(0);

    cout << "OP7: ";
    reset(4);
    adj[0][1] = adj[1][0] = 3;
    adj[0][2] = adj[2][0] = 1;
    adj[1][2] = adj[2][1] = 1;
    adj[1][3] = adj[3][1] = 2;
    adj[2][3] = adj[3][2] = 6;
    op7();

    cout << "OP8: ";
    op8();
    return 0;
}
