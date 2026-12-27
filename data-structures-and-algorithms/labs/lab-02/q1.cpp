#include <iostream>
#include <vector>

using namespace std;

int main() {
    int size;
    cout << "Enter the size of the array: ";
    cin >> size;

    if (size < 0) {
        cout << "Array size cannot be negative.\n";
        return 1;
    }

    vector<int> arr(size);

    for (int i = 0; i < size; ++i) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> arr[i];
    }

    cout << "The elements of the array are: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << '\n';

    int newSize;
    cout << "Enter the new size of the array: ";
    cin >> newSize;

    if (newSize < 0) {
        cout << "Array size cannot be negative.\n";
        return 1;
    }

    const int oldSize = static_cast<int>(arr.size());
    arr.resize(newSize);

    for (int i = oldSize; i < newSize; ++i) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> arr[i];
    }

    cout << "Resized array: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << '\n';
}
