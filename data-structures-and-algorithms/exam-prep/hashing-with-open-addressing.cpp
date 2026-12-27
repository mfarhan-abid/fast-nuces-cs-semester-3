#include <iostream>
using namespace std;

enum State { EMPTY, OCCUPIED, DELETED };

struct Entry {
    int key;
    int value;
    State state;
    Entry() : key(0), value(0), state(EMPTY) {}
};

class HashTable {
    Entry* table;
    int M;
    int n;
    int mode;

    int hashFunc(int key) {
        return ((key % M) + M) % M;
    }

    int hash2(int key) {
        return 5 - (((key % 5) + 5) % 5);
    }

    int linearProbe(int key, int j) {
        return (hashFunc(key) + j) % M;
    }

    int quadraticProbe(int key, int j) {
        return (hashFunc(key) + j * j) % M;
    }

    int doubleProbe(int key, int j) {
        return (hashFunc(key) + j * hash2(key)) % M;
    }

    int probe(int key, int j) {
        if (mode == 1) return linearProbe(key, j);
        if (mode == 2) return quadraticProbe(key, j);
        return doubleProbe(key, j);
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
        Entry* oldTable = table;
        M = nextPrime(2 * oldM + 1);
        table = new Entry[M];
        n = 0;
        for (int i = 0; i < oldM; i++)
            if (oldTable[i].state == OCCUPIED)
                insert(oldTable[i].key, oldTable[i].value);
        delete[] oldTable;
        cout << ">> Rehash " << oldM << " -> " << M << endl;
    }

public:
    HashTable(int size, int m) {
        M = size;
        n = 0;
        mode = m;
        table = new Entry[M];
    }

    ~HashTable() {
        delete[] table;
    }

    double loadFactor() {
        return (double)n / M;
    }

    void insert(int key, int value) {
        for (int j = 0; j < M; j++) {
            int idx = probe(key, j);
            if (table[idx].state == EMPTY) break;
            if (table[idx].state == OCCUPIED && table[idx].key == key) {
                table[idx].value = value;
                return;
            }
        }
        for (int j = 0; j < M; j++) {
            int idx = probe(key, j);
            if (table[idx].state != OCCUPIED) {
                table[idx].key = key;
                table[idx].value = value;
                table[idx].state = OCCUPIED;
                n++;
                if (loadFactor() > 0.75) rehash();
                return;
            }
        }
        cout << "Table full, could not insert " << key << endl;
    }

    bool search(int key, int& out) {
        for (int j = 0; j < M; j++) {
            int idx = probe(key, j);
            if (table[idx].state == EMPTY) return false;
            if (table[idx].state == OCCUPIED && table[idx].key == key) {
                out = table[idx].value;
                return true;
            }
        }
        return false;
    }

    bool remove(int key) {
        for (int j = 0; j < M; j++) {
            int idx = probe(key, j);
            if (table[idx].state == EMPTY) return false;
            if (table[idx].state == OCCUPIED && table[idx].key == key) {
                table[idx].state = DELETED;
                n--;
                return true;
            }
        }
        return false;
    }

    void display() {
        cout << "M = " << M << ", n = " << n << ", LF = " << loadFactor() << endl;
        for (int i = 0; i < M; i++) {
            cout << "[" << i << "] ";
            if (table[i].state == OCCUPIED) cout << "(" << table[i].key << "," << table[i].value << ")";
            else if (table[i].state == DELETED) cout << "DEL";
            else cout << "-";
            cout << endl;
        }
    }
};

void runDemo(string title, int mode) {
    cout << "===== " << title << " =====" << endl;
    HashTable h(7, mode);
    h.insert(50, 500);
    h.insert(700, 7000);
    h.insert(76, 760);
    h.insert(85, 850);
    h.insert(92, 920);
    h.display();

    cout << "remove 85 -> " << h.remove(85) << endl;
    int v;
    if (h.search(92, v)) cout << "search 92 -> " << v << endl;
    else cout << "search 92 -> not found" << endl;
    if (h.search(85, v)) cout << "search 85 -> " << v << endl;
    else cout << "search 85 -> not found" << endl;

    h.insert(8, 80);
    h.insert(92, 999);
    h.display();

    h.insert(73, 730);
    h.display();
}

int main() {
    runDemo("LINEAR", 1);
    runDemo("QUADRATIC", 2);
    runDemo("DOUBLE", 3);
    return 0;
}