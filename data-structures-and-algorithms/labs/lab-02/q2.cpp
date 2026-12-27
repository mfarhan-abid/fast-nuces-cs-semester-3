#include<iostream>
using namespace std;
int main(){
    int size;
    cout<<"enter the number of elements: ";
    cin>>size;
    while(size<=0){
        cout<<"enter the valid size";
        cin>>size;
    }
    int *arr=new int[size];
    for(int i=0;i<size;i++){
        cout<<"ente rthe element "<<i<<":";
        cin>>arr[i];
    }
    int choice,index;
    cout<<"1. Access"<<endl;
    cout<<"2. Modify"<<endl;
    cout<<"enter your choice: ";
    cin>>choice;
    cout<<"enter the index:";
    cin>>index;
    if(index>=0 && index < size){
        switch(choice){
            case 1:
            cout<<"element:"<<arr[index]<<endl;
            break;
            case 2:
            cout<<"enter the new value";
            cin>>arr[index];
            break;
            default:
            cout<<"invalid choice";

        }

    }
    else
    cout<<"invalid index";

    delete[] arr;

    

}