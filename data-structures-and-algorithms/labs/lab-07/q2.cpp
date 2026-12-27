#include <iostream>
using namespace std;
struct Student {
    int marks;
    int reg;
};
Student a[100000], tmp[100000];
long long score = 0;
void mergeSort(int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeSort(lo, mid);
    mergeSort(mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (a[i].marks >= a[j].marks) tmp[k++] = a[i++];
        else {
            score += mid - i + 1;
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];
    for (int x = lo; x <= hi; x++) a[x] = tmp[x];
}
int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i].marks;
        a[i].reg = i + 1;
    }
    mergeSort(0, n - 1);
    for (int i = 0; i < n && i < 10; i++)
        cout << a[i].marks << " (reg " << a[i].reg << ")" << endl;
    cout << "Unfairness score: " << score << endl;
    return 0;
}