#include <iostream>
#include <string>
using namespace std;

// node of linked list holds page name and link to next node....
struct Node {
    string page;
    Node* link;
};

// stack using linked list top points to latest page
class History {
    Node* top;
public:
    History() { top = NULL; }

    bool isEmpty() { return top == NULL; }

    // add new page at the top
    void push(string page) {
        Node* n = new (nothrow) Node; // nothrow so we can check failure
        if (n == NULL) {
            cout << "Heap allocation failed" << endl;
            return;
        }
        n->page = page;
        n->link = top; 
        top = n;       
    }

    // remove top page
    string pop() {
        if (isEmpty()) {
            cout << "History is empty" << endl;
            return "";
        }
        Node* temp = top;
        string p = temp->page;
        top = top->link; 
        delete temp;     
        return p;
    }

    // see current page
    string peek() {
        if (isEmpty()) return "";
        return top->page;
    }

    // remove current page and show the one before it
    void back() {
        if (isEmpty() || top->link == NULL) {
            cout << "Cannot go back" << endl;
            return;
        }
        pop();
        cout << "Now on: " << peek() << endl;
    }

    // print from latest to oldest
    void displayHistory() {
        Node* cur = top;
        while (cur != NULL) {
            cout << cur->page << endl;
            cur = cur->link; 
        }
    }
};

// stack just for brackets stores chars...
struct CNode {
    char ch;
    CNode* link;
};

bool isBalanced(string expr) {
    CNode* top = NULL;
    bool ok = true;

    for (int i = 0; i < (int)expr.length() && ok; i++) {
        char c = expr[i];

        // opening bracket -> push it
        if (c == '(' || c == '{' || c == '[') {
            CNode* n = new CNode;
            n->ch = c;
            n->link = top;
            top = n;
        }
        // closing bracket -> must match top...
        else if (c == ')' || c == '}' || c == ']') {
            if (top == NULL) {
                ok = false; 
            } else {
                char t = top->ch;
                if ((c == ')' && t == '(') || (c == '}' && t == '{') || (c == ']' && t == '[')) {
                    CNode* temp = top;
                    top = top->link;
                    delete temp; 
                } else {
                    ok = false; 
                }
            }
        }
    }

    // if something left in stack then not balanced...
    if (top != NULL) ok = false;
    while (top != NULL) { 
        CNode* temp = top;
        top = top->link;
        delete temp;
    }
    return ok;
}

int main() {
    History h;

    // visit 3 pages
    h.push("google.com");
    h.push("fast.edu.pk");
    h.push("github.com");

    cout << "History:" << endl;
    h.displayHistory();

    // go back once, should show fast.edu.pk
    h.back();

    // go back till only one page left
    h.back();
    h.back(); // this one prints Cannot go back

    // balanced tests
    cout << "{[()]} -> " << (isBalanced("{[()]}") ? "true" : "false") << endl;
    cout << "{[(])} -> " << (isBalanced("{[(])}") ? "true" : "false") << endl;

    return 0;
}
