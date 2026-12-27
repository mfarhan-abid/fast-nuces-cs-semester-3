#include <iostream>
using namespace std;


class Node
{
private:
    int data;
    Node* next;

public:
    Node(int value)
    {
        data = value;
        next = NULL;
    }

    int getData()
    {
        return data;
    }

    void setData(int value)
    {
        data = value;
    }

    Node* getNext()
    {
        return next;
    }

    void setNext(Node* ptr)
    {
        next = ptr;
    }
};


class LinkedList
{
private:
    Node* head;

public:

	Node* merger(Node *temp)
	{
		
	
	}
	

    LinkedList()
    {
        head = NULL;
    }

    ~LinkedList()
    {
        while (head != NULL)
        {
            deleteFirst();
        }
    }

    bool isEmpty()
    {
        return head == NULL;
    }

    void insertFirst(int value)
    {
        Node* newNode = new Node(value);

        newNode->setNext(head);
        head = newNode;
    }

    void insertLast(int value)
    {
        Node* newNode = new Node(value);

        if (head == NULL)
        {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->getNext() != NULL)
        {
            temp = temp->getNext();
        }

        temp->setNext(newNode);
    }

    void insertAfter(int key, int value)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->getData() == key)
            {
                Node* newNode = new Node(value);
                newNode->setNext(temp->getNext());
                temp->setNext(newNode);

                return;
            }

            temp = temp->getNext();
        }

        cout << "Value not found." << endl;
    }

    void deleteFirst()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;

        head = head->getNext();

        delete temp;
    }

    void deleteLast()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        // Only one node
        if (head->getNext() == NULL)
        {
            delete head;
            head = NULL;
            return;
        }

        Node* temp = head;

        while (temp->getNext()->getNext() != NULL)
        {
            temp = temp->getNext();
        }

        delete temp->getNext();
        temp->setNext(NULL);
    }

  
    void deleteValue(int value)
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        // If first node contains value
        if (head->getData() == value)
        {
            deleteFirst();
            return;
        }

        Node* temp = head;

        while (temp->getNext() != NULL)
        {
            if (temp->getNext()->getData() == value)
            {
                Node* deleteNode = temp->getNext();

                temp->setNext(deleteNode->getNext());

                delete deleteNode;

                return;
            }

            temp = temp->getNext();
        }

        cout << "Value not found." << endl;
    }

    bool search(int value)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->getData() == value)
            {
                return true;
            }

            temp = temp->getNext();
        }

        return false;
    }

    int getSize()
    {
        int count = 0;

        Node* temp = head;

        while (temp != NULL)
        {
            count++;

            temp = temp->getNext();
        }

        return count;
    }

    void display()
    {
        Node* temp = head;

        while (temp != NULL)
        {
            cout << temp->getData() << " -> ";

            temp = temp->getNext();
        }

        cout << "NULL" << endl;
    }

    int getFirst()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return -1;
        }

        return head->getData();
    }

    // Get last element
    int getLast()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return -1;
        }

        Node* temp = head;

        while (temp->getNext() != NULL)
        {
            temp = temp->getNext();
        }

        return temp->getData();
    }
};


// ==================== Main ====================
int main()
{
    LinkedList list;

    list.insertFirst(10);
    list.insertFirst(20);
    list.insertLast(30);
    list.insertLast(40);

    cout << "Linked List: ";
    list.display();

    list.insertAfter(20, 25);

    cout << "After inserting 25: ";
    list.display();

    list.deleteFirst();

    cout << "After deleting first: ";
    list.display();

    list.deleteLast();

    cout << "After deleting last: ";
    list.display();

    list.deleteValue(25);

    cout << "After deleting 25: ";
    list.display();

    cout << "Size: " << list.getSize() << endl;

    cout << "Searching 30: ";

    if (list.search(30))
        cout << "Found" << endl;
    else
        cout << "Not Found" << endl;


    return 0;
}
