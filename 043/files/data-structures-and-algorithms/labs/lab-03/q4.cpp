#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter size: ";
    cin >> n;
    int arr[n];
    cout << "Enter sorted scores: ";// the list must be sorted in order to find the number through this searching.
    for(int i = 0; i < n; i++)
        cin >> arr[i];
    int target;
    cout << "Enter target: ";
    cin >> target;
    int low = 0, high = n - 1;
    //this make sures the loop cintinues until low and high are same or target is founded in either high or low number array.
    while(low <= high && target >= arr[low] && target <= arr[high])
    {
        if(arr[low] == arr[high]){
            cout << "position: " << low << endl;
            if(arr[low] == target) //in this suppose the only one element is left now low and high are on same number and target is also the same number thne this conditons becames true..
                cout << "found at index: " << low;
            else
                cout << "Index: -1";
            return 0;
        }
        int pos = low + ((target - arr[low]) * (high - low)) / (arr[high] - arr[low]);// just the formmula which autmoatically calculates the target is either near the high or low...
        cout << " position: " << pos << endl;
        if(arr[pos] == target){
            cout << "found at index: " << pos;
            return 0;
        }
        if(arr[pos] < target) //continues the searching until the target isnt found step to next number.
            low = pos + 1;
        else
            high = pos - 1;
    }
    cout << "Index: -1";

    return 0;
}