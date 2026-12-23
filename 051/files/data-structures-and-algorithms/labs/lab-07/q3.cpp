#include <iostream>
using namespace std;
long long cmp = 0;
void swapInt(int &x, int &y) {
    int t = x;
    x = y;
    y = t;
}
void medianToEnd(int a[], int lo, int hi) {
    int mid = (lo + hi) / 2;
    if (a[lo] > a[mid]) swapInt(a[lo], a[mid]);
    if (a[lo] > a[hi]) swapInt(a[lo], a[hi]);
    if (a[mid] > a[hi]) swapInt(a[mid], a[hi]);
    swapInt(a[mid], a[hi]);
}
int partition(int a[], int lo, int hi) {
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) {
        cmp++;
        if (a[j] < pivot) {
            i++;
            swapInt(a[i], a[j]);
        }
    }
    swapInt(a[i + 1], a[hi]);
    return i + 1;
}
int quickSelect(int a[], int n, int k, bool fixed) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        if (fixed) medianToEnd(a, lo, hi);
        int p = partition(a, lo, hi);
        if (p == k) return a[p];
        if (k < p) hi = p - 1;
        else lo = p + 1;
    }
    return a[k];
}
void fastest(int a[], int n, int m) {
    quickSelect(a, n, m - 1, true);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (a[j] > a[j + 1]) swapInt(a[j], a[j + 1]);
    for (int i = 0; i < m; i++) cout << a[i] << " ";
    cout << endl;
}
int main() {
    int s[10] = {35, 33, 42, 10, 14, 19, 27, 44, 26, 31};
    medianToEnd(s, 0, 9);
    int p = partition(s, 0, 9);
    for (int i = 0; i < 10; i++) cout << s[i] << " ";
    cout << endl << "Dividing value index: " << p << endl;
    cout << "Middle runner: " << quickSelect(s, 10, 4, true) << endl;
    cout << "Fastest 3: ";
    fastest(s, 10, 3);
    int t[10000];
    for (int f = 0; f < 2; f++) {
        for (int i = 0; i < 10000; i++) t[i] = i;
        cmp = 0;
        quickSelect(t, 10000, 4999, f);
        cout << (f ? "Fixed" : "Old") << " ordered: " << cmp << endl;
        for (int i = 0; i < 10000; i++) t[i] = (i * 7919) % 10007;
        cmp = 0;
        quickSelect(t, 10000, 4999, f);
        cout << (f ? "Fixed" : "Old") << " shuffled: " << cmp << endl;
    }
   
    return 0;
}