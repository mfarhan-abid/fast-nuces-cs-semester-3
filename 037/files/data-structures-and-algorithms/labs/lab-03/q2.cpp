#include <iostream>
using namespace std;

void bubbleSort(int arr[], int n, int &swaps){
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++){
            if(arr[j] > arr[j + 1]){//in this there is comparsion btw two adjancent elements of list and based on comparsion the swapping being done in it..
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
cout << "Pass " << i + 1 << ": ";
for(int k = 0; k < n; k++)
        cout << arr[k] << " ";//after each iteration the list is being printed to hceck how the iteration is being done here..
        cout << endl;
    }
}

int main()
{  int n;
    cout << "Enter number of students: ";
    cin >> n;
    int arr[n];
    cout << "Enter marks: ";
    for(int i = 0; i < n; i++)
        cin >> arr[i];
    cout << "Unsorted: ";
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    int swaps = 0;
    bubbleSort(arr, n, swaps);

    cout << "Sorted: ";
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    cout << "Swaps: " << swaps;
    //printing first the unsorted version and then the sorted version and in end the total amount of sawps done during the whole sorting..

    return 0;
}