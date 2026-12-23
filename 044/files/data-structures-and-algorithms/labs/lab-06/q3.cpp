#include <iostream>
#include <string>
using namespace std;

bool blocked[20][20]; 
int backtracks = 0;   
int solutionsFound = 0;
int solutionTarget = 0; 
bool stopNow = false;   
bool showBoards = true;

// can we put queen at (row, col)
bool isSafe(int board[], int row, int col) {
    if (blocked[row][col]) return false; 

    for (int i = 0; i < row; i++) {
        // same column or same diagonal as earlier queen
        if (board[i] == col) return false;
        if (board[i] - col == i - row) return false;
        if (board[i] - col == row - i) return false;
    }
    return true;
}

void printBoard(int board[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << endl;
    }
    cout << endl;
}

// first solution only
bool solveNQueens(int board[], int n, int row) {
    if (row == n) return true; // all queens placed

    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col)) {
            board[row] = col; 
            if (solveNQueens(board, n, row + 1)) return true;
            board[row] = -1; 
            backtracks++;
        }
    }
    return false;
}

// find many solutions, stops when target reached
void solveMultiple(int board[], int n, int row) {
    if (stopNow) return;

    if (row == n) {
        solutionsFound++;
        if (showBoards) {
            cout << "Solution " << solutionsFound << ":" << endl;
            printBoard(board, n);
        }
        if (solutionTarget != 0 && solutionsFound >= solutionTarget) stopNow = true;
        return;
    }

    for (int col = 0; col < n; col++) {
        if (stopNow) return;
        if (isSafe(board, row, col)) {
            board[row] = col;
            solveMultiple(board, n, row + 1);
            board[row] = -1; // remove queen and try next column
            backtracks++;
        }
    }
}

int main() {
    int board[20];
    int n;

    // first solution 
    cout << "Enter N: ";
    cin >> n;
    for (int i = 0; i < n; i++) board[i] = -1;
    if (solveNQueens(board, n, 0)) printBoard(board, n);
    else cout << "No solution" << endl;

    // multiple solutions
    cout << "Enter how many solutions you want (0 for all): ";
    cin >> solutionTarget;
    for (int i = 0; i < n; i++) board[i] = -1;
    solutionsFound = 0;
    stopNow = false;
    showBoards = true;
    solveMultiple(board, n, 0);
    cout << "Solutions found: " << solutionsFound << endl;

    // count all for N = 4 to 8 
    solutionTarget = 0;
    showBoards = false; 
    for (int k = 4; k <= 8; k++) {
        for (int i = 0; i < k; i++) board[i] = -1;
        solutionsFound = 0;
        stopNow = false;
        solveMultiple(board, k, 0);
        cout << "N = " << k << " solutions = " << solutionsFound << endl;
    }

    // backtrack counts for N = 8
    for (int i = 0; i < 8; i++) board[i] = -1;
    backtracks = 0;
    solveNQueens(board, 8, 0);
    cout << "N=8 first solution backtracks: " << backtracks << endl;

    for (int i = 0; i < 8; i++) board[i] = -1;
    backtracks = 0;
    solutionsFound = 0;
    stopNow = false;
    solveMultiple(board, 8, 0);
    cout << "N=8 all solutions backtracks: " << backtracks << endl;
  

    // blocked squares
    int k, r, c;
    cout << "Enter number of blocked cells: ";
    cin >> k;
    for (int i = 0; i < k; i++) {
        cout << "Enter row and col: ";
        cin >> r >> c;
        blocked[r][c] = true;
    }
    int m = 6; 
    for (int i = 0; i < m; i++) board[i] = -1;
    if (solveNQueens(board, m, 0)) printBoard(board, m);
    else cout << "No solution" << endl;

    return 0;
}