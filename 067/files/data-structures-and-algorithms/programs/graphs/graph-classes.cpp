#include <iostream>
using namespace std;

// ================= 1. GRAPH AS A DYNAMIC 2D ARRAY (adjacency matrix) =================
class GraphMatrix {
private:
    int n;
    bool directed;
    int** adj;

    void allocate() {
        adj = new int*[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new int[n];
            for (int j = 0; j < n; j++) adj[i][j] = 0;
        }
    }

    void release() {
        for (int i = 0; i < n; i++) delete[] adj[i];
        delete[] adj;
    }

    void copyFrom(const GraphMatrix& other) {
        n = other.n;
        directed = other.directed;
        allocate();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) adj[i][j] = other.adj[i][j];
    }

    void dfsRec(int u, bool visited[]) {
        visited[u] = true;
        cout << u << " ";
        for (int v = 0; v < n; v++)
            if (adj[u][v] != 0 && !visited[v]) dfsRec(v, visited);
    }

public:
    GraphMatrix(int vertices, bool isDirected) {
        n = vertices;
        directed = isDirected;
        allocate();
    }

    ~GraphMatrix() {
        release();
    }

    GraphMatrix(const GraphMatrix& other) {
        copyFrom(other);
    }

    GraphMatrix& operator=(const GraphMatrix& other) {
        if (this != &other) {
            release();
            copyFrom(other);
        }
        return *this;
    }

    bool valid(int u) {
        return u >= 0 && u < n;
    }

    void addEdge(int u, int v, int w = 1) {
        if (!valid(u) || !valid(v)) {
            cout << "Invalid vertex" << endl;
            return;
        }
        adj[u][v] = w;
        if (!directed) adj[v][u] = w;
    }

    void removeEdge(int u, int v) {
        if (!valid(u) || !valid(v)) return;
        adj[u][v] = 0;
        if (!directed) adj[v][u] = 0;
    }

    bool hasEdge(int u, int v) {
        return valid(u) && valid(v) && adj[u][v] != 0;
    }

    int outDegree(int u) {
        int d = 0;
        for (int v = 0; v < n; v++)
            if (adj[u][v] != 0) d++;
        return d;
    }

    int inDegree(int u) {
        int d = 0;
        for (int v = 0; v < n; v++)
            if (adj[v][u] != 0) d++;
        return d;
    }

    int edgeCount() {
        int c = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (adj[i][j] != 0) c++;
        if (directed) return c;
        return c / 2;
    }

    void display() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) cout << adj[i][j] << " ";
            cout << endl;
        }
    }

    void BFS(int s) {
        bool* visited = new bool[n];
        int* q = new int[n];
        for (int i = 0; i < n; i++) visited[i] = false;
        int front = 0, rear = 0;
        visited[s] = true;
        q[rear++] = s;
        while (front < rear) {
            int u = q[front++];
            cout << u << " ";
            for (int v = 0; v < n; v++) {
                if (adj[u][v] != 0 && !visited[v]) {
                    visited[v] = true;
                    q[rear++] = v;
                }
            }
        }
        cout << endl;
        delete[] visited;
        delete[] q;
    }

    void DFS(int s) {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++) visited[i] = false;
        dfsRec(s, visited);
        cout << endl;
        delete[] visited;
    }
};

// ================= 2. GRAPH AS AN ARRAY OF LINKED LISTS (adjacency list) =================
struct Node {
    int vertex;
    int weight;
    Node* next;
    Node(int v, int w) {
        vertex = v;
        weight = w;
        next = NULL;
    }
};

class GraphList {
private:
    int n;
    bool directed;
    Node** head;

    void clearAll() {
        for (int i = 0; i < n; i++) {
            Node* cur = head[i];
            while (cur != NULL) {
                Node* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] head;
    }

    void copyFrom(const GraphList& other) {
        n = other.n;
        directed = other.directed;
        head = new Node*[n];
        for (int i = 0; i < n; i++) {
            head[i] = NULL;
            Node* tail = NULL;
            for (Node* p = other.head[i]; p != NULL; p = p->next) {
                Node* nn = new Node(p->vertex, p->weight);
                if (tail == NULL) head[i] = nn;
                else tail->next = nn;
                tail = nn;
            }
        }
    }

    void insertFront(int u, int v, int w) {
        Node* nn = new Node(v, w);
        nn->next = head[u];
        head[u] = nn;
    }

    bool deleteFromList(int u, int v) {
        Node* cur = head[u];
        Node* prev = NULL;
        while (cur != NULL && cur->vertex != v) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL) return false;
        if (prev == NULL) head[u] = cur->next;
        else prev->next = cur->next;
        delete cur;
        return true;
    }

    void dfsRec(int u, bool visited[]) {
        visited[u] = true;
        cout << u << " ";
        for (Node* p = head[u]; p != NULL; p = p->next)
            if (!visited[p->vertex]) dfsRec(p->vertex, visited);
    }

public:
    GraphList(int vertices, bool isDirected) {
        n = vertices;
        directed = isDirected;
        head = new Node*[n];
        for (int i = 0; i < n; i++) head[i] = NULL;
    }

    ~GraphList() {
        clearAll();
    }

    GraphList(const GraphList& other) {
        copyFrom(other);
    }

    GraphList& operator=(const GraphList& other) {
        if (this != &other) {
            clearAll();
            copyFrom(other);
        }
        return *this;
    }

    bool hasEdge(int u, int v) {
        for (Node* p = head[u]; p != NULL; p = p->next)
            if (p->vertex == v) return true;
        return false;
    }

    void addEdge(int u, int v, int w = 1) {
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid vertex" << endl;
            return;
        }
        if (hasEdge(u, v)) {
            cout << "Edge " << u << "-" << v << " already exists" << endl;
            return;
        }
        insertFront(u, v, w);
        if (!directed) insertFront(v, u, w);
    }

    void removeEdge(int u, int v) {
        if (!deleteFromList(u, v)) {
            cout << "Edge " << u << "-" << v << " not found" << endl;
            return;
        }
        if (!directed) deleteFromList(v, u);
    }

    int degree(int u) {
        int d = 0;
        for (Node* p = head[u]; p != NULL; p = p->next) d++;
        return d;
    }

    void display() {
        for (int i = 0; i < n; i++) {
            cout << i << " -> ";
            for (Node* p = head[i]; p != NULL; p = p->next) cout << p->vertex << "(" << p->weight << ") ";
            cout << endl;
        }
    }

    void BFS(int s) {
        bool* visited = new bool[n];
        int* q = new int[n];
        for (int i = 0; i < n; i++) visited[i] = false;
        int front = 0, rear = 0;
        visited[s] = true;
        q[rear++] = s;
        while (front < rear) {
            int u = q[front++];
            cout << u << " ";
            for (Node* p = head[u]; p != NULL; p = p->next) {
                if (!visited[p->vertex]) {
                    visited[p->vertex] = true;
                    q[rear++] = p->vertex;
                }
            }
        }
        cout << endl;
        delete[] visited;
        delete[] q;
    }

    void DFS(int s) {
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++) visited[i] = false;
        dfsRec(s, visited);
        cout << endl;
        delete[] visited;
    }

    void topoSort() {
        int* indeg = new int[n];
        int* q = new int[n];
        for (int i = 0; i < n; i++) indeg[i] = 0;
        for (int u = 0; u < n; u++)
            for (Node* p = head[u]; p != NULL; p = p->next) indeg[p->vertex]++;
        int front = 0, rear = 0, count = 0;
        for (int u = 0; u < n; u++)
            if (indeg[u] == 0) q[rear++] = u;
        while (front < rear) {
            int u = q[front++];
            cout << u << " ";
            count++;
            for (Node* p = head[u]; p != NULL; p = p->next) {
                indeg[p->vertex]--;
                if (indeg[p->vertex] == 0) q[rear++] = p->vertex;
            }
        }
        cout << endl;
        if (count != n) cout << "Cycle: no topological order" << endl;
        delete[] indeg;
        delete[] q;
    }
};

int main() {
    cout << "===== GraphMatrix (undirected) =====" << endl;
    GraphMatrix g(5, false);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(7, 1);
    g.display();
    cout << "edges = " << g.edgeCount() << ", degree(3) = " << g.outDegree(3) << endl;
    cout << "BFS: ";
    g.BFS(0);
    cout << "DFS: ";
    g.DFS(0);

    cout << "--- copy constructor, then change the copy ---" << endl;
    GraphMatrix h = g;
    h.removeEdge(3, 4);
    cout << "original has 3-4? " << (g.hasEdge(3, 4) ? "yes" : "no") << endl;
    cout << "copy has 3-4?     " << (h.hasEdge(3, 4) ? "yes" : "no") << endl;

    cout << "--- assignment operator ---" << endl;
    GraphMatrix k(2, true);
    k = g;
    k = k;
    cout << "k edges = " << k.edgeCount() << endl;

    cout << "===== GraphMatrix (directed) =====" << endl;
    GraphMatrix d(3, true);
    d.addEdge(0, 1);
    d.addEdge(2, 1);
    cout << "in(1) = " << d.inDegree(1) << ", out(1) = " << d.outDegree(1) << ", edges = " << d.edgeCount() << endl;

    cout << "===== GraphList (undirected, weighted) =====" << endl;
    GraphList L(5, false);
    L.addEdge(0, 1, 4);
    L.addEdge(0, 2, 2);
    L.addEdge(1, 3, 5);
    L.addEdge(2, 3, 8);
    L.addEdge(3, 4, 2);
    L.addEdge(1, 0, 9);
    L.display();
    cout << "BFS: ";
    L.BFS(0);
    cout << "DFS: ";
    L.DFS(0);
    L.removeEdge(0, 2);
    L.removeEdge(0, 4);
    cout << "after removing 0-2:" << endl;
    L.display();

    cout << "--- copy is deep ---" << endl;
    GraphList M = L;
    M.removeEdge(3, 4);
    cout << "L degree(4) = " << L.degree(4) << ", M degree(4) = " << M.degree(4) << endl;

    cout << "===== GraphList (directed) topological sort =====" << endl;
    GraphList dag(6, true);
    dag.addEdge(5, 2);
    dag.addEdge(5, 0);
    dag.addEdge(4, 0);
    dag.addEdge(4, 1);
    dag.addEdge(2, 3);
    dag.addEdge(3, 1);
    dag.topoSort();
    dag.addEdge(1, 5);
    dag.topoSort();
    return 0;
}
