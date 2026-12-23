#include<iostream>
using namespace std;

class Node{
public:
int data;
Node*next;

Node(int value){
    data=value;
    next=NULL;
}
};

class LinkedList{
    Node*head;

public:
    LinkedList(){
    head=NULL;
}
void insert(int value){
    Node *newNode=new Node(value);

if(head==NULL){
    head=newNode;
return;
}

Node*temp=head;
while(temp->next!=NULL)
temp=temp->next;

temp->next=newNode;
}

void arrange(){// in this we just made 2 new nodes even and odd save all the nodes into them according to there even or oddness
Node*evenHead=NULL;
Node*evenTail=NULL;
Node*oddHead=NULL;
Node*oddTail=NULL;
Node*temp=head;

while(temp!=NULL){
Node*next=temp->next;
temp->next=NULL;

if(temp->data%2==0){
if(evenHead==NULL){
evenHead=temp;
evenTail=temp;//here we just preserving both the tail and head
}
else{
evenTail->next=temp;//so if its not the first element then new node will connect the tail node next and tail is updated to that number
evenTail=temp;
}
}
else{//samething doing for even is doing for the odd node
if(oddHead==NULL){
oddHead=temp; 
oddTail=temp;
}
else{
oddTail->next=temp;
oddTail=temp;
}
}

temp=next;
}

//joining both even and odd lists
if(evenHead==NULL)
head=oddHead;
else{
head=evenHead;
evenTail->next=oddHead;
}
}

void display(){
Node*temp=head;

while(temp!=NULL){
cout<<temp->data<<"->";
temp=temp->next;
}

cout<<"NULL";
}
};

int main(){
LinkedList list;
int n,value;

//take input
cout<<"Enter number of nodes: ";
cin>>n;

cout<<"Enter values: ";
for(int i=0;i<n;i++){
cin>>value;
list.insert(value);
}

//put even numbers before odd numbers
list.arrange();

//display list
cout<<"Modified list: ";
list.display();

return 0;
}