#include <iostream>
using namespace std;

int main() {
    int arr[] = {5, 2, 9, 1, 7};
    int size = 5;

    // Insertion Sort
    for (int i = 1; i < size; i++) {

        int j = i;

        // Compare current element with previous elements
        // and shift smaller element towards the left
        while (j > 0 && arr[j] < arr[j - 1]) {

            int temp = arr[j];
            arr[j] = arr[j - 1];
            arr[j - 1] = temp;

            j--;
        }
    }

    // Display sorted array
    cout << "Sorted Array: ";

    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
