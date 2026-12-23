#include <iostream>
#include <string>
using namespace std;

// stack made with array, size is 5
class Stack {
    int arr[5];
    int top;
public:
    Stack() { top = -1; } // top -1 means stack is empty

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == 4; }

    // put value on top, if full then overflow...
    void push(int x) {
        if (isFull()) {
            cout << "Stack Overflow" << endl;
            return;
        }
        arr[++top] = x;
    }

    // remove top value, if empty then underflow..
    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow" << endl;
            return -1;
        }
        return arr[top--];
    }

    // just see the top value, dont remove it..
    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return -1;
        }
        return arr[top];
    }
};

// reverse a word using the stack...
string reverseString(string s) {
    // char stack of our own because the class above is for int
    // so we store the ascii value of each char in the int stack
    Stack st;
    string result = "";
    for (int i = 0; i < (int)s.length() && i < 5; i++) {
        st.push((int)s[i]); // push every char as number
    }
    while (!st.isEmpty()) {
        result += (char)st.pop(); // pop gives chars in reverse order
    }
    return result;
}

int main() {
    Stack s;

    // push 5 task id
    s.push(101);
    s.push(102);
    s.push(103);
    s.push(104);
    s.push(105);

    // 6th push should give overflow
    s.push(106);

    // pop two tasks
    cout << "Popped: " << s.pop() << endl;
    cout << "Popped: " << s.pop() << endl;

    // show top task
    cout << "Top task: " << s.peek() << endl;

    // pop till empty
    while (!s.isEmpty()) {
        cout << "Popped: " << s.pop() << endl;
    }

    // one extra pop gives underflow
    s.pop();

    // reverse string test
    cout << "Reverse of FAST: " << reverseString("FAST") << endl;

    return 0;
}