#include <iostream>
using namespace std;

int steps = 0; // counts cells visited

bool isSafe(int** maze, int n, int x, int y) {
    return (x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == 1);
}

// find one path, backtrack if it fails
bool ratInMaze(int** maze, int** sol, int n, int x, int y) {
    if (!isSafe(maze, n, x, y)) return false;

    steps++;
    sol[x][y] = 1; // mark this cell 

    // reached the end
    if (x == n - 1 && y == n - 1) return true;

    // try going down, then forward (right)
    if (ratInMaze(maze, sol, n, x + 1, y)) return true;
    if (ratInMaze(maze, sol, n, x, y + 1)) return true;

    sol[x][y] = 0; // (backtrack)
    return false;
}


bool ratInMazeBuggy(int** maze, int** sol, int n, int x, int y) {
    if (x == n - 1 && y == n - 1) {
        sol[x][y] = 1;
        return true; // wrong when destination is 0
    }
    if (isSafe(maze, n, x, y)) {
        sol[x][y] = 1;
        if (ratInMazeBuggy(maze, sol, n, x + 1, y)) return true;
        if (ratInMazeBuggy(maze, sol, n, x, y + 1)) return true;
        sol[x][y] = 0;
    }
    return false;
}

// count every possible path, dont stop at first one
int countPaths(int** maze, int n, int x, int y) {
    if (!isSafe(maze, n, x, y)) return 0;
    if (x == n - 1 && y == n - 1) return 1; 
    
    return countPaths(maze, n, x + 1, y) + countPaths(maze, n, x, y + 1);
}

void printMatrix(int** m, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << m[i][j] << " ";
        cout << endl;
    }
}

int main() {
    int n;
    cout << "Enter N: ";
    cin >> n;

    // make maze and solution as dynamic 2D arrays
    int** maze = new int*[n];
    int** sol = new int*[n];
    for (int i = 0; i < n; i++) {
        maze[i] = new int[n];
        sol[i] = new int[n];
    }

    cout << "Enter maze (1 = open, 0 = blocked):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> maze[i][j];
            sol[i][j] = 0; // solution starts empty
        }
    }

    // solve
    steps = 0;
    if (ratInMaze(maze, sol, n, 0, 0)) {
        cout << "Solution:" << endl;
        printMatrix(sol, n);
        cout << "Cells visited before path found: " << steps << endl;
    } else {
        cout << "No path exists" << endl;
    }

    // count all paths
    cout << "Total paths: " << countPaths(maze, n, 0, 0) << endl;

    // show the bug (only matters when last cell is 0)
    if (maze[n - 1][n - 1] == 0) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) sol[i][j] = 0;
        bool r = ratInMazeBuggy(maze, sol, n, 0, 0);
        cout << "Buggy version says path found: " << (r ? "yes (wrong)" : "no") << endl;
    }

    // free memory
    for (int i = 0; i < n; i++) {
        delete[] maze[i];
        delete[] sol[i];
    }
    delete[] maze;
    delete[] sol;

    return 0;
}
