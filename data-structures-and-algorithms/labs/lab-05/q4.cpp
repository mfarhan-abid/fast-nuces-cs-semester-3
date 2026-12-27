#include <iostream>
#include <string>
using namespace std;

// simple char stack using array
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

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}

string infixToPostfix(string infix) {
    CharStack st;
    string out = "";

    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];

        // operand goes straight to output
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            out += c;
        }
        // ( is just pushed
        else if (c == '(') {
            st.push(c);
        }
        // ) pops everything till (
        else if (c == ')') {
            while (!st.isEmpty() && st.peek() != '(') {
                out += st.pop();
            }
            if (!st.isEmpty()) st.pop(); // remove the ( also
        }
        // operator
        else {
            // pop operators that are higher or equal precedence
            while (!st.isEmpty() && st.peek() != '(') {
                bool popIt;
                if (c == '^') popIt = prec(c) < prec(st.peek());
                else popIt = prec(c) <= prec(st.peek());
                if (!popIt) break;
                out += st.pop();
            }
            st.push(c);
        }
    }

    // put whatever is left in the stack
    while (!st.isEmpty()) {
        out += st.pop();
    }
    return out;
}

int main() {
    string tests[5] = {"A+B*C", "(A+B)*C", "A+B*C-D/E", "(A+B)*(C-D)/E", "A^B^C"};

    for (int i = 0; i < 5; i++) {
        cout << tests[i] << " -> " << infixToPostfix(tests[i]) << endl;
    }
    return 0;
}