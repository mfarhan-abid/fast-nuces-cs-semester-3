#include<iostream>
using namespace std;
int main(){
    int row;
    cout<<"enter the size of row;";
    cin>>row;
    int **arr=new int*[row];
    int *col=new int [row];
    for (int i=0;i<row;i++){
        cout << "enter columns for row " << i << ": ";
        cin>>col[i];
        arr[i]=new int[col[i]];
    }

    for (int i = 0; i < row; i++){
        cout << "enter values for row " << i << ": ";
        for (int j = 0; j < col[i]; j++){
            cin >> arr[i][j];
        }
    }
    for (int i = 0; i < row; i++){
        cout << "the values for row " << i << ": ";
        for (int j = 0; j < col[i]; j++){
            cout<< arr[i][j];
        }
        cout<<endl;
    }
    for(int i=0;i<row;i++){
        int max=arr[i][0];
        for(int j=1;j<col[i];j++){
            if(arr[i][j]>max){
                max=arr[i][j];
            }
        }
        cout<<"row "<<i<<": size = "<<col[i]<<", max = "<<max<<endl;
    }
    for(int i=0;i<row;i++){
        delete[] arr[i];
    }

    delete[] arr;
    delete[] col;

}