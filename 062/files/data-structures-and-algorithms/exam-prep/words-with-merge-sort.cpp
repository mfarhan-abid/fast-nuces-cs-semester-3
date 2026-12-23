// H5: String keys. Count word frequencies in a chained hash table,
//     then MERGE SORT: frequency DESC, tie -> word ASC (a before z)
#include <iostream>
#include <string>
using namespace std;

struct WordCount {
    string word;
    int count;
};

struct Node {
    WordCount data;
    Node* next;
    Node(string w) : next(nullptr) { data.word = w; data.count = 1; }
};

class WordTable {
private:
    Node** table;
    int M;

    int hashFunc(string s) {                    // polynomial hash, Lab 10 manual
        int h = 0;
        for (int i = 0; i < (int)s.length(); i++)
            h = (h * 256 + s[i]) % M;
        return h;
    }

public:
    WordTable(int size) : M(size) {
        table = new Node*[M];
        for (int i = 0; i < M; i++) table[i] = nullptr;
    }
    ~WordTable() {
        for (int i = 0; i < M; i++)
            while (table[i]) {
                Node* t = table[i];
                table[i] = t->next;
                delete t;
            }
        delete[] table;
    }

    void add(string w) {                        // count + 1, or new node with count 1
        int idx = hashFunc(w);
        for (Node* cur = table[idx]; cur; cur = cur->next)
            if (cur->data.word == w) { cur->data.count++; return; }
        Node* nn = new Node(w);
        nn->next = table[idx];
        table[idx] = nn;
    }

    int collect(WordCount out[]) {
        int k = 0;
        for (int i = 0; i < M; i++)
            for (Node* cur = table[i]; cur; cur = cur->next)
                out[k++] = cur->data;
        return k;
    }
};

bool comesBefore(WordCount a, WordCount b) {
    if (a.count != b.count) return a.count > b.count;   // key 1: count DESC
    return a.word < b.word;                             // key 2: alphabetical
}

void merge(WordCount a[], int lo, int mid, int hi) {
    int n1 = mid - lo + 1, n2 = hi - mid;
    WordCount* L = new WordCount[n1];
    WordCount* R = new WordCount[n2];
    for (int i = 0; i < n1; i++) L[i] = a[lo + i];
    for (int j = 0; j < n2; j++) R[j] = a[mid + 1 + j];
    int i = 0, j = 0, k = lo;
    while (i < n1 && j < n2) {
        if (comesBefore(R[j], L[i])) a[k++] = R[j++];   // right only if strictly before
        else a[k++] = L[i++];                           // ties keep left first (stable)
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void mergeSort(WordCount a[], int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeSort(a, lo, mid);
    mergeSort(a, mid + 1, hi);
    merge(a, lo, mid, hi);
}

// split a sentence on spaces, lowercase every word, strip punctuation
int splitWords(string text, string words[]) {
    int k = 0;
    string cur = "";
    for (int i = 0; i <= (int)text.length(); i++) {
        char c = (i < (int)text.length()) ? text[i] : ' ';
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        if (c >= 'a' && c <= 'z') cur += c;
        else if (cur != "") { words[k++] = cur; cur = ""; }
    }
    return k;
}

int main() {
    string text = "The cat and the dog. The dog ran, and the cat sat!";
    string words[100];
    int w = splitWords(text, words);

    WordTable t(7);
    for (int i = 0; i < w; i++) t.add(words[i]);

    WordCount arr[100];
    int k = t.collect(arr);
    mergeSort(arr, 0, k - 1);

    for (int i = 0; i < k; i++)
        cout << arr[i].word << " " << arr[i].count << endl;
    return 0;
}
