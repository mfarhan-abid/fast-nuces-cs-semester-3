#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node(int value){
        data = value;
        next = NULL;
    }
};
class CircularLinkedList
{
private:
    Node* head;
public:
    CircularLinkedList(){ 
        head = NULL;}
    
  void insertEnd(int value) {
        Node* newNode = new Node(value);

        if(head == NULL){
            head = newNode;
            newNode->next = head; // point back to head keeping the linklist circular
            return;
        }

        Node* temp = head;

        while(temp->next != head)
            temp = temp->next;

        temp->next = newNode;
        newNode->next = head; // keep circular link
    }

    void insertBeginning(int value)
    {
        Node* newNode = new Node(value);

        if(head == NULL){
            head = newNode;
            newNode->next = head; // first node points to itself
            return;
        }
        Node* temp = head;
        while(temp->next != head)
            temp = temp->next;
        newNode->next = head;
        temp->next = newNode;
        head = newNode; // new node becomes head
    }
    void insertPosition(int value, int position)
    {
        if(position == 1){
            insertBeginning(value);//its the ifrst so just do the same thing did in insert at first operation..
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

            if(temp == head){//list is trasversed completely and target is not there.
                cout << "Invalid position\n";
                return;
            }
        }

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode; // insert node
    }

    void deleteNode(int value){
        if(head == NULL){
            cout << "List is empty\n";
            return;
        }
        if(head->data == value){
            Node* temp = head;
            if(head->next == head)
            {
                head = NULL;
                delete temp; // delete only node which it contains
                return;
            }

            Node* last = head;
            while(last->next != head)
                last = last->next;

            head = head->next;
            last->next = head;
            delete temp; // delete old head which was same as temp.
            return;
        }

        Node* temp = head;
        while(temp->next != head && temp->next->data != value)
            temp = temp->next;
        if(temp->next == head){
            cout << "Node not found\n";
            return;
        }
        Node* del = temp->next;
        temp->next = del->next;
        delete del; // remove selected node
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
    CircularLinkedList list;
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