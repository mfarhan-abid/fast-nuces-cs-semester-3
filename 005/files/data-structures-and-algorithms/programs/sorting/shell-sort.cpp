#include <iostream>
using namespace std;

int main() {
    int arr[10] = {12, 34, 54, 2, 3, 25, 18, 7, 45, 10};
    int size = 10;

    // Shell Sort
    for (int gap = size / 2; gap > 0; gap = gap / 2) {

        for (int i = gap; i < size; i++) {

            int temp = arr[i];
            int j = i;

            // Compare elements with the given gap
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j = j - gap;
            }

            arr[j] = temp;
        }
    }

    cout << "Sorted Array: ";

    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
