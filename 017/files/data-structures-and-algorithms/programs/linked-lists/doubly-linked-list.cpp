#include <iostream>
using namespace std;

class Node
{
private:
    int data;
    Node* next;
    Node* prev;

public:

    Node(int value)
    {
        data = value;
        next = NULL;
        prev = NULL;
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

    Node* getPrev()
    {
        return prev;
    }

    void setPrev(Node* ptr)
    {
        prev = ptr;
    }
};

class DoublyLinkedList
{
private:
    Node* head;

public:

    DoublyLinkedList()
    {
        head = NULL;
    }

    ~DoublyLinkedList()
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
            return;
        }

        newNode->setNext(head);
        head->setPrev(newNode);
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

        // Go to last node
        while (temp->getNext() != NULL)
        {
            temp = temp->getNext();
        }

        temp->setNext(newNode);
        newNode->setPrev(temp);
    }

    void insertAfter(int key, int value)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->getData() == key)
            {
                Node* newNode = new Node(value);

                newNode->setPrev(temp);
                newNode->setNext(temp->getNext());

                // If temp is not last node
                if (temp->getNext() != NULL)
                {
                    temp->getNext()->setPrev(newNode);
                }

                temp->setNext(newNode);

                return;
            }

            temp = temp->getNext();
        }

        cout << "Value not found." << endl;
    }

    void insertBefore(int key, int value)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->getData() == key)
            {
                Node* newNode = new Node(value);

                newNode->setNext(temp);
                newNode->setPrev(temp->getPrev());

                // If temp is not first node
                if (temp->getPrev() != NULL)
                {
                    temp->getPrev()->setNext(newNode);
                }
                else
                {
                    // temp is head
                    head = newNode;
                }

                temp->setPrev(newNode);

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

        if (head != NULL)
        {
            head->setPrev(NULL);
        }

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

        // Go to last node
        while (temp->getNext() != NULL)
        {
            temp = temp->getNext();
        }
        
        temp->getPrev()->setNext(NULL);

        delete temp;
    }

    void deleteValue(int value)
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->getData() == value)
            {
                // First node
                if (temp == head)
                {
                    deleteFirst();
                    return;
                }

                // Middle or last node
                if (temp->getPrev() != NULL)
                {
                    temp->getPrev()->setNext(temp->getNext());
                }

                if (temp->getNext() != NULL)
                {
                    temp->getNext()->setPrev(temp->getPrev());
                }

                delete temp;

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


    void displayForward()
    {
        Node* temp = head;

        while (temp != NULL)
        {
            cout << temp->getData() << " <-> ";

            temp = temp->getNext();
        }

        cout << "NULL" << endl;
    }

    void displayBackward()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;

        // First go to last node
        while (temp->getNext() != NULL)
        {
            temp = temp->getNext();
        }

        // Now traverse backwards
        while (temp != NULL)
        {
            cout << temp->getData() << " <-> ";

            temp = temp->getPrev();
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


int main()
{
    DoublyLinkedList list;

    list.insertFirst(30);
    list.insertFirst(20);
    list.insertFirst(10);

    cout << "List after insertFirst:" << endl;
    list.displayForward();

    list.insertLast(40);
    list.insertLast(50);

    cout << "\nList after insertLast:" << endl;
    list.displayForward();


    list.insertAfter(30, 35);

    cout << "\nAfter inserting 35 after 30:" << endl;
    list.displayForward();

    list.insertBefore(40, 38);

    cout << "\nAfter inserting 38 before 40:" << endl;
    list.displayForward();

    cout << "\nForward Traversal:" << endl;
    list.displayForward();

    cout << "\nBackward Traversal:" << endl;
    list.displayBackward();

    list.deleteFirst();

    cout << "\nAfter deleting first:" << endl;
    list.displayForward();
    
    list.deleteLast();

    cout << "\nAfter deleting last:" << endl;
    list.displayForward();

    list.deleteValue(35);

    cout << "\nAfter deleting 35:" << endl;
    list.displayForward();

    cout << "\nSearching 30: ";

    if (list.search(30))
        cout << "Found" << endl;
    else
        cout << "Not Found" << endl;

    cout << "\nSize: " << list.getSize() << endl;


    cout << "First Element: " << list.getFirst() << endl;
    cout << "Last Element: " << list.getLast() << endl;

    list.displayForward();

    return 0;
}
