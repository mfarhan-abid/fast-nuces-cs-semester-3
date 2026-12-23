#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node* prev;
    Node(int value){
        data = value;
        next = NULL;
        prev = NULL;
    }
};
class CircularDoublyLinkedList
{
private:
    Node* head;
public:
    CircularDoublyLinkedList(){ 
        head = NULL;}
    void insertEnd(int value) {
        Node* newNode = new Node(value);

        if(head == NULL){
            head = newNode;
            newNode->next = head;
            newNode->prev = head; // first node points to itself from both sides
            return;
        }

        Node* last = head->prev;

        newNode->next = head;
        newNode->prev = last;
        last->next = newNode;
        head->prev = newNode; // new node added at the end keeping the list circular
    }

    void insertBeginning(int value)
    {
        Node* newNode = new Node(value);

        if(head == NULL){
            head = newNode;
            newNode->next = head;
            newNode->prev = head; // first node points to itself from both sides
            return;
        }

        Node* last = head->prev;

        newNode->next = head;
        newNode->prev = last;
        last->next = newNode;
        head->prev = newNode;
        head = newNode; // new node becomes head
    }

    void insertPosition(int value, int position)
    {
        if(position == 1){
            insertBeginning(value);//its the first so just do the same thing did in insert at first operation..
            return;
        }

        if(head == NULL)
        {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        for(int i = 1; i < position - 1; i++)
        {
            temp = temp->next;

            if(temp == head){//list is traversed completely and target is not there.
                cout << "Invalid position\n";
                return;
            }
        }

        Node* newNode = new Node(value);

        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode; // insert node and connect it from both sides
    }

    void deleteNode(int value){
        if(head == NULL){
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        do{
            if(temp->data == value)
                break;

            temp = temp->next;
        }
        while(temp != head);

        if(temp->data != value){
            cout << "Node not found\n";
            return;
        }

        if(head->next == head)
        {
            head = NULL;
            delete temp; // delete only node which it contains
            return;
        }

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        if(temp == head)
            head = temp->next; // move head if the first node is deleted

        delete temp; // remove selected node
    }

    void print(){
        if(head == NULL){
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        do{
            cout << temp->data << " ";
            temp = temp->next;
        }
        while(temp != head); // stop when back at head until that continues to print

        cout << endl;
    }
};

int main()
{
    CircularDoublyLinkedList list;
    //inserting some random node values at end of locations
    list.insertEnd(10);
    list.insertEnd(20);
    list.insertEnd(30);

    cout << "List: ";
    list.print();

    list.insertBeginning(5);//at begining

    cout << "After beginning: ";
    list.print();

    list.insertPosition(15, 3);//inseritng 15 at third position

    cout << "After position: ";
    list.print();

    list.deleteNode(20);//deleting the node contain 20 value

    cout << "After deletion: ";
    list.print();

    return 0;
}