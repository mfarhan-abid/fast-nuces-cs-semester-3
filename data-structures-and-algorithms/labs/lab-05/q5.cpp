#include <iostream>
#include <string>
using namespace std;

#define QSIZE 100

// circular queue of chars
class CircularQueue {
    char arr[QSIZE];
    int front, rear;
public:
    CircularQueue() { front = -1; rear = -1; }
    bool isEmpty() { return front == -1; }
    bool isFull() { return (rear + 1) % QSIZE == front; }

    void enqueue(char c) {
        if (isFull()) { cout << "Queue is full" << endl; return; }
        if (front == -1) front = 0;
        rear = (rear + 1) % QSIZE; // wrap around
        arr[rear] = c;
    }

    char dequeue() {
        if (isEmpty()) return '\0';
        char c = arr[front];
        if (front == rear) { front = -1; rear = -1; }
        else front = (front + 1) % QSIZE;
        return c;
    }

    // go through the queue and make a string
    string toString() {
        string s = "";
        if (isEmpty()) return s;
        int i = front;
        while (true) {
            s += arr[i];
            if (i == rear) break;
            i = (i + 1) % QSIZE;
        }
        return s;
    }
};

// char stack (for operators and brackets)
class CharStack {
    char arr[100];
    int top;
public:
    CharStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    void push(char c) { arr[++top] = c; }
    char pop() { return arr[top--]; }
    char peek() { return arr[top]; }
};

// int stack 
class IntStack {
    int arr[100];
    int top;
public:
    IntStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    void push(int x) { arr[++top] = x; }
    int pop() { return arr[top--]; }
};

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}

bool isDigit(char c) { return c >= '0' && c <= '9'; }

// check brackets using a stack, before converting anything
bool validate(string e) {
    CharStack st;
    for (int i = 0; i < (int)e.length(); i++) {
        char c = e[i];
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}') {
            if (st.isEmpty()) return false;
            char t = st.pop();
            if ((c == ')' && t != '(') || (c == ']' && t != '[') || (c == '}' && t != '{'))
                return false;
        }
    }
    return st.isEmpty(); // leftover opening bracket means invalid
}

// main converter, output goes into the circular queue
void convert(string infix, bool isPrefix, CircularQueue &q) {
    CharStack st;
    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];

        if (isDigit(c)) {
            q.enqueue(c); // number goes to output
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.isEmpty() && st.peek() != '(') q.enqueue(st.pop());
            if (!st.isEmpty()) st.pop();
        } else if (prec(c) > 0) {
            while (!st.isEmpty() && st.peek() != '(') {
                int pc = prec(c), pt = prec(st.peek());
                bool popIt;
                if (!isPrefix) {
                    // postfix: ^ is right assoc so no pop on equal, others pop on equal
                    popIt = (c == '^') ? (pc < pt) : (pc <= pt);
                } else {
                    // prefix : ^ pops on equal, others only on higher
                    popIt = (c == '^') ? (pc <= pt) : (pc < pt);
                }
                if (!popIt) break;
                q.enqueue(st.pop());
            }
            st.push(c);
        }
    }
    while (!st.isEmpty()) q.enqueue(st.pop()); // empty the stack
}

string infixToPostfix(string infix) {
    CircularQueue q;
    convert(infix, false, q);
    cout << "Output queue (front to rear): ";
    string r = q.toString();
    for (int i = 0; i < (int)r.length(); i++) cout << r[i] << " ";
    cout << endl;
    return r;
}

string infixToPrefix(string infix) {
    //reverse the string and swap ( and )
    string rev = "";
    for (int i = (int)infix.length() - 1; i >= 0; i--) {
        char c = infix[i];
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
        rev += c;
    }
    //convert it
    CircularQueue q;
    convert(rev, true, q);
    string out = q.toString();
    // reverse the result
    string res = "";
    for (int i = (int)out.length() - 1; i >= 0; i--) res += out[i];
    return res;
}

int power(int a, int b) {
    int r = 1;
    for (int i = 0; i < b; i++) r *= a;
    return r;
}

int applyOp(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return b == 0 ? 0 : a / b; // avoid divide by zero crash
    return power(a, b); 
}

// scan left to right, first pop is the right operand
int evaluatePostfix(string p) {
    IntStack st;
    for (int i = 0; i < (int)p.length(); i++) {
        char c = p[i];
        if (isDigit(c)) st.push(c - '0');
        else {
            int b = st.pop(); // right
            int a = st.pop(); // left
            st.push(applyOp(a, b, c));
        }
    }
    return st.pop();
}

// scan right to left, first pop is the left operand
int evaluatePrefix(string p) {
    IntStack st;
    for (int i = (int)p.length() - 1; i >= 0; i--) {
        char c = p[i];
        if (isDigit(c)) st.push(c - '0');
        else {
            int a = st.pop(); 
            int b = st.pop(); 
            st.push(applyOp(a, b, c));
        }
    }
    return st.pop();
}

int main() {
    string expr = "";
    int choice;

    do {
        cout << "\n1. Enter expression" << endl;
        cout << "2. Show postfix" << endl;
        cout << "3. Show prefix" << endl;
        cout << "4. Evaluate" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter expression: ";
            cin >> expr;
            if (!validate(expr)) {
                cout << "Invalid Expression" << endl;
                expr = ""; // throw it away
            }
        } else if (choice >= 2 && choice <= 4) {
            if (expr == "") {
                cout << "Enter a valid expression first" << endl;
            } else if (choice == 2) {
                string post = infixToPostfix(expr); // also prints the queue
                cout << "Postfix: " << post << endl;
            } else if (choice == 3) {
                cout << "Prefix: " << infixToPrefix(expr) << endl;
            } else {
                string post = infixToPostfix(expr);
                string pre = infixToPrefix(expr);
                cout << "Postfix result: " << evaluatePostfix(post) << endl;
                cout << "Prefix result: " << evaluatePrefix(pre) << endl;
            }
        }
    } while (choice != 5);

    return 0;
}