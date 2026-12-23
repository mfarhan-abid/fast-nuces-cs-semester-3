#include<iostream>
using namespace std;

int main(){
    int size;
    cout<<"enter the number of product IDs: ";
    cin>>size;
    int *arr=new int[size];//size is being declared dynamically .
    cout<<"enter product IDs: ";
    for(int i=0;i<size;i++){
        cin>>arr[i];
    }
    cout<<"original array: ";
    for(int i=0;i<size;i++){
        cout<<arr[i]<<" ";
    }
    for(int i=0;i<size-1;i++){
        for(int j=0;j<size-i-1;j++){//list is being sorted through binary sorting
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
    cout<<"\nsorted array: ";
    for(int i=0;i<size;i++){
        cout<<arr[i]<<" ";
    }
    int key;
    cout<<"\nenter product ID to search: ";//now the number to be finded is taken as input..
    cin>>key;

    int left=0;
    int right=size-1;
    int found=-1;

    while(left<=right){
        int mid=(left+right)/2;//in binary searching we take one middle part of list if the required number is greater than it then low is shift after mid and new mid is calculated this steps contiunes until the number is same as middle number...
        cout<<"\nleft = "<<left<<" mid = "<<mid<<" right = "<<right<<endl;

        if(arr[mid]==key){
            found=mid;
            break;
        }
        else if(arr[mid]<key)
            left=mid+1;
        
        else
            right=mid-1;
        
    }
    if(found!=-1)
        cout<<"product ID found at index "<<found<<endl;
    
    else
        cout<<"product ID not found"<<endl;
    

    delete[] arr;

    return 0;
}