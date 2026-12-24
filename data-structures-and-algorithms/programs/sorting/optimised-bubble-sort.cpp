#include <iostream>
using namespace std;

int main() {
    int arr[] = {5, 2, 9, 1, 7};
    int size = 5;

    for (int i = 0; i < size - 1; i++) {
        
        bool swapped = false;

        for (int j = 0; j < size - 1 - i; j++) {
            
            // Compare adjacent elements
            if (arr[j] > arr[j + 1]) {
                
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swapped = true;
            }
        }

        // If no swapping occurred, array is already sorted
        if (swapped == false) {
            break;
        }
    }

    cout << "Sorted Array: ";

    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
