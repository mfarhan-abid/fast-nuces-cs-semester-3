#include <iostream>
using namespace std;

void selectionSort(int arr[], int n, int &swaps){
    for(int i = 0; i < n - 1; i++){
        int min = i;
        //in this we are just finding the smallest elment in list after each iteration the first element form previous iteration is jumped to next one...
        for(int j = i + 1; j < n; j++){
            if(arr[j] < arr[min])
                min = j;
        }//here it shows that if min isnt equal to i like the smallest number isnt the first one in list swap it with the first one..
        if(min != i){
            int temp = arr[i];
            arr[i] = arr[min];
            arr[min] = temp;
            swaps++;
        }
    }
}

int main()
{
    int n;
    cout << "enter number of books: ";
    cin >> n;

    int arr[n];
    cout << "enter book IDs: ";
    for(int i = 0; i < n; i++)
        cin >> arr[i];
    cout << "original: ";//print the unsorted version
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;

    int swaps = 0;
    selectionSort(arr, n, swaps);
    cout << "sorted: ";//print the sorted version..
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    cout << "swaps: " << swaps;

    return 0;
}