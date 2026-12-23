// H4: Hash table of records (chaining) -> array -> QUICK SORT with two keys
// Example: employee ID -> (name, rating). Sort rating DESC, tie -> ID ASC.
#include <iostream>
#include <string>
using namespace std;

struct Employee {
    int id;
    string name;
    int rating;
};

struct Node {
    Employee data;
    Node* next;
    Node(Employee e) : data(e), next(nullptr) {}
};

class EmployeeTable {
private:
    Node** table;
    int M, n;
    int hashFunc(int id) { return ((id % M) + M) % M; }

public:
    EmployeeTable(int size) : M(size), n(0) {
        table = new Node*[M];
        for (int i = 0; i < M; i++) table[i] = nullptr;
    }
    ~EmployeeTable() {
        for (int i = 0; i < M; i++)
            while (table[i]) {
                Node* t = table[i];
                table[i] = t->next;
                delete t;
            }
        delete[] table;
    }

    void insert(Employee e) {                      // same id -> update record
        int idx = hashFunc(e.id);
        for (Node* cur = table[idx]; cur; cur = cur->next)
            if (cur->data.id == e.id) { cur->data = e; return; }
        Node* nn = new Node(e);
        nn->next = table[idx];
        table[idx] = nn;
        n++;
    }

    int size() { return n; }

    // Step 2 of every Q3: copy every record out of the table into an array
    int collect(Employee out[]) {
        int k = 0;
        for (int i = 0; i < M; i++)
            for (Node* cur = table[i]; cur; cur = cur->next)
                out[k++] = cur->data;
        return k;
    }
};

// the ONLY place the sorting rule lives
bool comesBefore(Employee a, Employee b) {
    if (a.rating != b.rating) return a.rating > b.rating;   // key 1: rating DESC
    return a.id < b.id;                                     // key 2: id ASC
}

// Lomuto partition (Lab 07): pivot = last element
int partition(Employee a[], int low, int high) {
    Employee pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++)
        if (comesBefore(a[j], pivot)) {           // was: a[j] <= pivot
            i++;
            swap(a[i], a[j]);
        }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(Employee a[], int low, int high) {
    if (low < high) {
        int p = partition(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main() {
    EmployeeTable t(5);
    t.insert({104, "Sara", 80});
    t.insert({101, "Ali", 95});
    t.insert({109, "Hina", 80});
    t.insert({102, "Omar", 70});
    t.insert({107, "Zaid", 95});
    t.insert({102, "Omar", 88});                   // update Omar's rating

    Employee arr[100];
    int k = t.collect(arr);
    cout << "Table order:";
    for (int i = 0; i < k; i++) cout << " " << arr[i].id;
    cout << endl;

    quickSort(arr, 0, k - 1);
    cout << "Sorted (rating desc, id asc):" << endl;
    for (int i = 0; i < k; i++)
        cout << arr[i].id << " " << arr[i].name << " " << arr[i].rating << endl;
    return 0;
}
