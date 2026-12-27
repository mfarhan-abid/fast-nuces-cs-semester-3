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


class CircularLinkedList
{
private:
    Node* head;

public:

    CircularLinkedList()
    {
        head = NULL;
    }

    ~CircularLinkedList()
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

        // Empty list
        if (head == NULL)
        {
            head = newNode;

            // Last node points to head
            newNode->setNext(head);

            return;
        }

        Node* temp = head;

        // Find last node
        while (temp->getNext() != head)
        {
            temp = temp->getNext();
        }

        newNode->setNext(head);

        temp->setNext(newNode);

        head = newNode;
    }


    void insertLast(int value)
    {
        Node* newNode = new Node(value);

        // Empty list
        if (head == NULL)
        {
            head = newNode;
            newNode->setNext(head);

            return;
        }

        Node* temp = head;

        // Find last node
        while (temp->getNext() != head)
        {
            temp = temp->getNext();
        }

        temp->setNext(newNode);

        newNode->setNext(head);
    }


    void insertAfter(int key, int value)
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;

        do
        {
            if (temp->getData() == key)
            {
                Node* newNode = new Node(value);

                newNode->setNext(temp->getNext());
                temp->setNext(newNode);

                return;
            }

            temp = temp->getNext();

        } while (temp != head);

        cout << "Value not found." << endl;
    }


    void insertBefore(int key, int value)
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }
        
        if (head->getData() == key)
        {
            insertFirst(value);
            return;
        }

        Node* temp = head;

        while (temp->getNext() != head)
        {
            if (temp->getNext()->getData() == key)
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

        // Only one node
        if (head->getNext() == head)
        {
            delete head;
            head = NULL;

            return;
        }

        Node* temp = head;

        // Find last node
        while (temp->getNext() != head)
        {
            temp = temp->getNext();
        }

        Node* deleteNode = head;

        head = head->getNext();

        // Last node points to new head
        temp->setNext(head);

        delete deleteNode;
    }


    void deleteLast()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        // Only one node
        if (head->getNext() == head)
        {
            delete head;
            head = NULL;

            return;
        }

        Node* temp = head;

        // Find second-last node
        while (temp->getNext()->getNext() != head)
        {
            temp = temp->getNext();
        }

        Node* deleteNode = temp->getNext();

        temp->setNext(head);

        delete deleteNode;
    }


    void deleteValue(int value)
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        // If value is at head
        if (head->getData() == value)
        {
            deleteFirst();
            return;
        }

        Node* temp = head;

        while (temp->getNext() != head)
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
        if (head == NULL)
        {
            return false;
        }

        Node* temp = head;

        do
        {
            if (temp->getData() == value)
            {
                return true;
            }

            temp = temp->getNext();

        } while (temp != head);

        return false;
    }


    int getSize()
    {
        if (head == NULL)
        {
            return 0;
        }

        int count = 0;

        Node* temp = head;

        do
        {
            count++;

            temp = temp->getNext();

        } while (temp != head);

        return count;
    }


    void display()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;

        do
        {
            cout << temp->getData() << " -> ";

            temp = temp->getNext();

        } while (temp != head);

        cout << "HEAD" << endl;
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

    int getLast()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return -1;
        }

        Node* temp = head;

        while (temp->getNext() != head)
        {
            temp = temp->getNext();
        }

        return temp->getData();
    }
};

int main()
{
    CircularLinkedList list;
    list.insertFirst(30);
    list.insertFirst(20);
    list.insertFirst(10);

    cout << "After insertFirst:" << endl;
    list.display();

    list.insertLast(40);
    list.insertLast(50);

    cout << "\nAfter insertLast:" << endl;
    list.display();

    list.insertAfter(30, 35);

    cout << "\nAfter inserting 35 after 30:" << endl;
    list.display();


    list.insertBefore(40, 38);

    cout << "\nAfter inserting 38 before 40:" << endl;
    list.display();

    list.deleteFirst();

    cout << "\nAfter deleting first:" << endl;
    list.display();

    list.deleteLast();

    cout << "\nAfter deleting last:" << endl;
    list.display();

    list.deleteValue(35);

    cout << "\nAfter deleting 35:" << endl;
    list.display();

    cout << "\nSearching 30: ";

    if (list.search(30))
        cout << "Found" << endl;
    else
        cout << "Not Found" << endl;

    cout << "\nSize: " << list.getSize() << endl;


    cout << "First Element: " << list.getFirst() << endl;
    cout << "Last Element: " << list.getLast() << endl;


    return 0;
}
