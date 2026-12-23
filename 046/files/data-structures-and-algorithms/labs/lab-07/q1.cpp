#include <iostream>
using namespace std;
struct Node {
    int val;
    Node* next;
};
struct Tray {
    Node* head;
    Node* tail;
};
int radixSort(int a[], int n) {
    int mx = 0, rounds = 0;
    for (int i = 0; i < n; i++)
        if (a[i] > mx) mx = a[i];
    for (int e = 1; mx / e > 0; e *= 10) {
        rounds++;
        Tray t[10];
        for (int d = 0; d < 10; d++) t[d].head = t[d].tail = NULL;
        for (int i = 0; i < n; i++) {
            int d = (a[i] / e) % 10;
            Node* x = new Node;
            x->val = a[i];
            x->next = NULL;
            if (t[d].tail == NULL) t[d].head = t[d].tail = x;
            else {
                t[d].tail->next = x;
                t[d].tail = x;
            }
        }
        cout << "Round " << rounds << endl;
        int k = 0;
        for (int d = 0; d < 10; d++) {
            cout << "Tray " << d << ": ";
            Node* p = t[d].head;
            while (p != NULL) {
                cout << p->val << " ";
                a[k++] = p->val;
                Node* temp = p;
                p = p->next;
                delete temp;
            }
            cout << endl;
        }
    }
    return rounds;
}
int main() {
    int n, a[5000], neg[5000], pos[5000], nn = 0, np = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] < 0) neg[nn++] = -a[i];
        else pos[np++] = a[i];
    }
    int r1 = radixSort(neg, nn);
    int r2 = radixSort(pos, np);
    for (int i = nn - 1; i >= 0; i--) cout << -neg[i] << " ";
    for (int i = 0; i < np; i++) cout << pos[i] << " ";
    cout << endl << "Rounds: " << (r1 > r2 ? r1 : r2) << endl;
    return 0;
}