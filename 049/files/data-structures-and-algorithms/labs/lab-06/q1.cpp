#include <iostream>
using namespace std;

// sum of 1 to n
int sumToN(int n) {
    if (n == 0) return 0; 
    return n + sumToN(n - 1);
}

// factorial of n
long factorial(int n) {
    if (n <= 1) return 1; 
    return n * factorial(n - 1);
}


// prints n down to 1, calls itself directly
void countdown(int n) {
    if (n == 0) return;
    cout << n << " ";
    countdown(n - 1);
}

bool isOdd(int n);

bool isEven(int n) {
    if (n == 0) return true;
    return isOdd(n - 1);
}

bool isOdd(int n) {
    if (n == 0) return false;
    return isEven(n - 1);
}

// recursive call is the last thing done = tail recursion
void printDescending(int n) {
    if (n == 0) return;
    cout << n << " ";
    printDescending(n - 1);
}

// printing happens after the call comes back = non-tail recursion
void printAscending(int n) {
    if (n == 0) return;
    printAscending(n - 1);
    cout << n << " ";
}

// manual function: print a then call with a/2
void Funct(int a) {
    if (a == 0) return;
    cout << a << " ";
    Funct(a / 2);
}

// nested recursion
int fun(int n) {
    if (n > 100) return n - 10;
    return fun(fun(n + 11)); // call inside a call
}

// fibonacci with call counters 
int calls = 0;     
int memoCalls = 0; 

int fib(int n) {
    calls++;
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int memo[100]; 

int fibMemo(int n) {
    memoCalls++;
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n]; 
    memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
    return memo[n];
}

int main() {
    cout << "sumToN(5) = " << sumToN(5) << endl;
    cout << "factorial(5) = " << factorial(5) << endl;

    cout << "Countdown: ";
    countdown(5);
    cout << endl;

    cout << "isEven(7) = " << (isEven(7) ? "true" : "false") << endl;
    cout << "isOdd(7) = " << (isOdd(7) ? "true" : "false") << endl;

    cout << "Descending: ";
    printDescending(5);
    cout << endl;
    cout << "Ascending: ";
    printAscending(5);
    cout << endl;

    cout << "Funct(20): ";
    Funct(20);
    cout << endl;

    int tests[5] = {95, 99, 100, 101, 150};
    for (int i = 0; i < 5; i++) {
        cout << "fun(" << tests[i] << ") = " << fun(tests[i]) << endl;
    }

    // naive fib calls
    calls = 0;
    fib(5);
    cout << "fib(5) naive calls = " << calls << endl;
    calls = 0;
    fib(10);
    cout << "fib(10) naive calls = " << calls << endl;

    // memo fib calls
    for (int i = 0; i < 100; i++) memo[i] = -1;
    memoCalls = 0;
    fibMemo(5);
    cout << "fib(5) memo calls = " << memoCalls << endl;
    for (int i = 0; i < 100; i++) memo[i] = -1;
    memoCalls = 0;
    fibMemo(10);
    cout << "fib(10) memo calls = " << memoCalls << endl;


    return 0;
}