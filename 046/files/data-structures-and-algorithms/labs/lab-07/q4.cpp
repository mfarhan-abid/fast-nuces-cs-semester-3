#include <iostream>
#include <string>
using namespace std;
struct Node {
    int id;
    string name;
    int sev;
    Node* next;
};
struct Patient {
    int id;
    string name;
    int sev;
};
long long cmp = 0, moves = 0;
Node* merge(Node* a, Node* b) {
    Node dummy;
    Node* tail = &dummy;
    while (a != NULL && b != NULL) {
        cmp++;
        if (a->sev >= b->sev) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
        moves++;
    }
    tail->next = (a != NULL) ? a : b;
    return dummy.next;
}
Node* mergeSortList(Node* head) {
    if (head == NULL || head->next == NULL) return head;
    Node* slow = head;
    Node* fast = head->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node* second = slow->next;
    slow->next = NULL;
    return merge(mergeSortList(head), mergeSortList(second));
}
void radix(Patient a[], int n) {
    Patient out[10];
    int k = 0;
    for (int s = 5; s >= 1; s--)
        for (int i = 0; i < n; i++) {
            cmp++;
            if (a[i].sev == s) {
                out[k++] = a[i];
                moves++;
            }
        }
    for (int i = 0; i < n; i++) a[i] = out[i];
}
void mergeSortArr(Patient a[], Patient tmp[], int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeSortArr(a, tmp, lo, mid);
    mergeSortArr(a, tmp, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        cmp++;
        if (a[i].sev >= a[j].sev) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
        moves++;
    }
    while (i <= mid) {
        tmp[k++] = a[i++];
        moves++;
    }
    while (j <= hi) {
        tmp[k++] = a[j++];
        moves++;
    }
    for (int x = lo; x <= hi; x++) a[x] = tmp[x];
}
void quickSort(Patient a[], int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[hi].sev, i = lo - 1;
    for (int j = lo; j < hi; j++) {
        cmp++;
        if (a[j].sev > pivot) {
            i++;
            Patient t = a[i];
            a[i] = a[j];
            a[j] = t;
            moves++;
        }
    }
    Patient t = a[i + 1];
    a[i + 1] = a[hi];
    a[hi] = t;
    moves++;
    quickSort(a, lo, i);
    quickSort(a, i + 2, hi);
}
void show(Patient a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i].name << "(" << a[i].sev << ") ";
    cout << endl << "Comparisons: " << cmp << " Moves: " << moves << endl;
}
int main() {
    int ids[4] = {1, 2, 3, 4}, sevs[4] = {3, 5, 3, 5};
    string names[4] = {"Ali", "Sana", "Bilal", "Hina"};
    Node* head = NULL;
    Node* tail = NULL;
    for (int i = 0; i < 4; i++) {
        Node* x = new Node;
        x->id = ids[i];
        x->name = names[i];
        x->sev = sevs[i];
        x->next = NULL;
        if (head == NULL) head = tail = x;
        else {
            tail->next = x;
            tail = x;
        }
    }
    head = mergeSortList(head);
    cout << "Linked list: ";
    for (Node* p = head; p != NULL; p = p->next) cout << p->name << "(" << p->sev << ") ";
    cout << endl << "Comparisons: " << cmp << " Moves: " << moves << endl;
    Patient a[4], tmp[4];
    for (int m = 0; m < 3; m++) {
        for (int i = 0; i < 4; i++) {
            a[i].id = ids[i];
            a[i].name = names[i];
            a[i].sev = sevs[i];
        }
        cmp = 0;
        moves = 0;
        if (m == 0) {
            cout << "Radix: ";
            radix(a, 4);
        } else if (m == 1) {
            cout << "Merge sort: ";
            mergeSortArr(a, tmp, 0, 3);
        } else {
            cout << "Quick sort: ";
            quickSort(a, 0, 3);
        }
        show(a, 4);
    }
   
}