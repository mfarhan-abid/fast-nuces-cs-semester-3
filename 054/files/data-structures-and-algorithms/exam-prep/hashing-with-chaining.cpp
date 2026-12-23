#include <iostream>
using namespace std;

struct Node {
    int key;
    int value;
    Node* next;
    Node(int k, int v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
    Node** table;
    int M;
    int n;

    int hashFunc(int key) {
        return ((key % M) + M) % M;
    }

    bool isPrime(int x) {
        if (x < 2) return false;
        for (int i = 2; i * i <= x; i++)
            if (x % i == 0) return false;
        return true;
    }

    int nextPrime(int x) {
        while (!isPrime(x)) x++;
        return x;
    }

    void rehash() {
        int oldM = M;
        Node** oldTable = table;
        M = nextPrime(2 * oldM + 1);
        table = new Node*[M];
        for (int i = 0; i < M; i++) table[i] = nullptr;
        for (int i = 0; i < oldM; i++) {
            Node* cur = oldTable[i];
            while (cur != nullptr) {
                Node* nxt = cur->next;
                int idx = hashFunc(cur->key);
                cur->next = table[idx];
                table[idx] = cur;
                cur = nxt;
            }
        }
        delete[] oldTable;
        cout << ">> Rehash " << oldM << " -> " << M << endl;
    }

public:
    HashTable(int size = 7) {
        M = size;
        n = 0;
        table = new Node*[M];
        for (int i = 0; i < M; i++) table[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < M; i++) {
            Node* cur = table[i];
            while (cur != nullptr) {
                Node* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] table;
    }

    double loadFactor() {
        return (double)n / M;
    }

    void insert(int key, int value) {
        int idx = hashFunc(key);
        Node* cur = table[idx];
        while (cur != nullptr) {
            if (cur->key == key) {
                cur->value = value;
                return;
            }
            cur = cur->next;
        }
        Node* nn = new Node(key, value);
        nn->next = table[idx];
        table[idx] = nn;
        n++;
        if (loadFactor() > 0.75) rehash();
    }

    bool search(int key, int& out) {
        int idx = hashFunc(key);
        Node* cur = table[idx];
        while (cur != nullptr) {
            if (cur->key == key) {
                out = cur->value;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    bool remove(int key) {
        int idx = hashFunc(key);
        Node* cur = table[idx];
        Node* prev = nullptr;
        while (cur != nullptr && cur->key != key) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;
        if (prev == nullptr) table[idx] = cur->next;
        else prev->next = cur->next;
        delete cur;
        n--;
        return true;
    }

    void display() {
        cout << "M = " << M << ", n = " << n << ", LF = " << loadFactor() << endl;
        for (int i = 0; i < M; i++) {
            cout << "[" << i << "]";
            int count = 0;
            Node* cur = table[i];
            while (cur != nullptr) {
                cout << " -> (" << cur->key << "," << cur->value << ")";
                count++;
                cur = cur->next;
            }
            cout << "  {" << count << "}" << endl;
        }
    }
};

int main() {
    HashTable h(7);
    h.insert(50, 500);
    h.insert(700, 7000);
    h.insert(76, 760);
    h.insert(85, 850);
    h.insert(92, 920);
    h.display();

    h.insert(-3, 1);
    h.insert(85, 999);
    h.display();

    int v;
    if (h.search(85, v)) cout << "search 85 -> " << v << endl;
    else cout << "search 85 -> not found" << endl;
    if (h.search(13, v)) cout << "search 13 -> " << v << endl;
    else cout << "search 13 -> not found" << endl;

    cout << "remove 50 -> " << h.remove(50) << endl;
    cout << "remove 50 again -> " << h.remove(50) << endl;
    h.display();
    return 0;
}