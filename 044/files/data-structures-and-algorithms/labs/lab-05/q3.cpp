#include <iostream>
using namespace std;

#define N 5

//linear queue
class LinearQueue {
    int arr[N];
    int front, rear;
public:
    LinearQueue() { front = -1; rear = -1; }

    bool isEmpty() { return front == -1 || front > rear; }
    bool isFull() { return rear == N - 1; } 

    void enqueue(int x) {
        if (isFull()) {
            cout << "Queue is full (" << x << " rejected)" << endl;
            return;
        }
        if (front == -1) front = 0; // first element
        arr[++rear] = x;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return arr[front++]; // front just moves ahead
    }

    void display() {
        if (isEmpty()) { cout << "Queue is empty" << endl; return; }
        for (int i = front; i <= rear; i++) cout << arr[i] << " ";
        cout << endl;
    }
};

// circular queue
class CircularQueue {
    int arr[N];
    int front, rear;
public:
    CircularQueue() { front = -1; rear = -1; }

    bool isEmpty() { return front == -1; }
    // full when rear is just behind front (wrapping)
    bool isFull() { return (rear + 1) % N == front; }

    void enqueue(int x) {
        if (isFull()) {
            cout << "Queue is full (" << x << " rejected)" << endl;
            return;
        }
        if (front == -1) front = 0;
        rear = (rear + 1) % N; 
        arr[rear] = x;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return -1;
        }
        int x = arr[front];
        if (front == rear) { // last element removed, reset
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % N;
        }
        return x;
    }

    void display() {
        if (isEmpty()) { cout << "Queue is empty" << endl; return; }
        int i = front;
        while (true) {
            cout << arr[i] << " ";
            if (i == rear) break;
            i = (i + 1) % N;
        }
        cout << endl;
    }

    // count elements using only front and rear 
    int countElements() {
        if (isEmpty()) return 0;
        if (rear >= front) return rear - front + 1; 
        return N - front + rear + 1;               
    }
};

int main() {
    cout << " Linear Queue" << endl;
    LinearQueue lq;
    // enqueue 10..50
    for (int i = 10; i <= 50; i += 10) lq.enqueue(i);
    // dequeue 3 times
    for (int i = 0; i < 3; i++)
    cout << "Dequeued: " << lq.dequeue() << endl;
    lq.enqueue(60);
    lq.enqueue(70);
    // dequeue until empty (6 calls)
    for (int i = 0; i < 6; i++)
     cout << "Dequeued: " << lq.dequeue() << endl;

    cout << endl << "Circular Queue" << endl;
    CircularQueue cq;
    for (int i = 10; i <= 50; i += 10)
    cq.enqueue(i);
    for (int i = 0; i < 3; i++) 
    cout << "Dequeued: " << cq.dequeue() << endl;
    cq.enqueue(60); 
    cq.enqueue(70);
    cout << "Elements now: " << cq.countElements() << endl;
    cq.display();
    for (int i = 0; i < 6; i++)
    cout << "Dequeued: " << cq.dequeue() << endl;


    return 0;
}