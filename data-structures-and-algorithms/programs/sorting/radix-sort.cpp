#include <iostream>
#include <vector>
using namespace std;

int getMax(int arr[], int size)
{
    int max = arr[0];

    for (int i = 1; i < size; i++)
    {
        if (arr[i] > max)
            max = arr[i];
    }

    return max;
}

void radixSort(int arr[], int size)
{
    int max = getMax(arr, size);

    // Process each digit
    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        // Create 10 buckets
        vector<int> buckets[10];

        // Put elements into buckets
        for (int i = 0; i < size; i++)
        {
            int digit = (arr[i] / exp) % 10;
            buckets[digit].push_back(arr[i]);
        }

        // Collect elements from buckets
        int index = 0;

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < buckets[i].size(); j++)
            {
                arr[index] = buckets[i][j];
                index++;
            }
        }
    }
}

int main()
{
    int arr[] = {170, 45, 75, 90, 802, 24, 2, 66};
    int size = 8;

    radixSort(arr, size);

    cout << "Sorted array: ";

    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";

    return 0;
}
