#include <iostream>
using namespace std;

int main() {
    int arr[] = {5, 2, 9, 1, 7};
    int size = 5;

    // Selection Sort
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;

        // Find the smallest element
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        // Swap smallest element with leftmost unsorted element
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }

    // Display sorted array
    cout << "Sorted Array: ";
    
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
