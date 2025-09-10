#include <iostream>
#include <queue>
#include <vector>
#include <unistd.h>  // for usleep()
#include <cctype>    // for toupper()
using namespace std;

const int ROWS = 7;
const int COLS = 9;

char maze[ROWS][COLS] = {
    {'#','#','#','#','#','#','#','#','#'},
    {'#','S',' ',' ','#',' ',' ',' ','#'},
    {'#',' ','#',' ','#',' ','#',' ','#'},
    {'#',' ','#',' ',' ',' ','#',' ','#'},
    {'#',' ','#','#','#',' ','#',' ','#'},
    {'#',' ',' ',' ','#',' ',' ','E','#'},
    {'#','#','#','#','#','#','#','#','#'}
};

int startX = 1, startY = 1; // 'S'
int endX   = 5, endY   = 7; // 'E'
int playerX = startX, playerY = startY;

void printMaze() {
    system("clear"); // clears console on Mac/Linux
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == playerX && j == playerY)
                cout << 'P' << " ";
            else
                cout << maze[i][j] << " ";
        }
        cout << endl;
    }
}

// Check if move is valid
bool isValid(int x, int y, vector< vector<bool> > &visited) {
    return (x >= 0 && x < ROWS && y >= 0 && y < COLS &&
            maze[x][y] != '#' && !visited[x][y]);
}

// BFS shortest path
void BFS() {
    vector< vector<bool> > visited(ROWS, vector<bool>(COLS, false));
    vector< vector< pair<int,int> > > parent(ROWS, vector< pair<int,int> >(COLS, make_pair(-1,-1)));

    queue< pair<int,int> > q;
    q.push(make_pair(startX, startY));
    visited[startX][startY] = true;

    int dx[4] = {-1,1,0,0};
    int dy[4] = {0,0,-1,1};

    while (!q.empty()) {
        pair<int,int> curr = q.front(); q.pop();
        int x = curr.first, y = curr.second;
        if (x == endX && y == endY) break;

        for (int i=0; i<4; i++) {
            int nx = x+dx[i], ny = y+dy[i];
            if (isValid(nx, ny, visited)) {
                visited[nx][ny] = true;
                parent[nx][ny] = make_pair(x,y);
                q.push(make_pair(nx,ny));
            }
        }
    }

    // Backtrack shortest path
    vector< pair<int,int> > path;
    for (pair<int,int> p = make_pair(endX,endY); p.first != -1; p = parent[p.first][p.second])
        path.push_back(p);

    // Display path step-by-step
    for (int i = path.size()-1; i >= 0; i--) {
        playerX = path[i].first;
        playerY = path[i].second;
        printMaze();
        usleep(300000); // 0.3s delay
    }
}

// DFS helper with parent tracking and animation
bool DFSUtil(int x, int y,
             vector<vector<bool>> &visited,
             vector<vector<pair<int,int>>> &parent) {

    visited[x][y] = true;

    // Animate current position
    playerX = x;
    playerY = y;
    printMaze();
    usleep(300000); // 0.3s delay

    // If exit found, stop recursion
    if (x == endX && y == endY) return true;

    // Explore in UBLR order
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS &&
            maze[nx][ny] != '#' && !visited[nx][ny]) {

            parent[nx][ny] = make_pair(x, y);

            if (DFSUtil(nx, ny, visited, parent)) return true;
        }
    }

    return false;
}

// DFS main function with BFS-style path reconstruction
void DFS() {
    vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
    vector<vector<pair<int,int>>> parent(ROWS, vector<pair<int,int>>(COLS, make_pair(-1, -1)));

    if (!DFSUtil(startX, startY, visited, parent)) {
        cout << "No path found with DFS!" << endl;
        return;
    }

    // Reconstruct path
    vector<pair<int,int>> path;
    for (pair<int,int> p = make_pair(endX, endY); p.first != -1; p = parent[p.first][p.second])
        path.push_back(p);
    reverse(path.begin(), path.end());

    // Animate path step by step
    for (size_t i = 0; i < path.size(); i++) {
        playerX = path[i].first;
        playerY = path[i].second;
        printMaze();
        usleep(300000); // optional delay for visualization
    }

    cout << "🎉 DFS reached the exit!" << endl;
}



// Player controls
void playGame() {
    char move;
    while (true) {
        printMaze();
        cout << "Move (U=Up, D=Down, L=Left, R=Right) or Q to quit: ";
        cin >> move;
        move = toupper(move);

        int nx = playerX, ny = playerY;
        if (move == 'U') nx--;       // Up
        else if (move == 'D') nx++;  // Down 
        else if (move == 'L') ny--;  // Left
        else if (move == 'R') ny++;  // Right
        else if (move == 'Q') break; // Quit

        if (maze[nx][ny] != '#') {
            playerX = nx; playerY = ny;
        }

        if (playerX == endX && playerY == endY) {
            printMaze();
            cout << "🎉 You reached the exit!" << endl;
            break;
        }
    }
}

int main() {
    cout << "Maze Game (C++)\n";
    cout << "1. Play manually\n";
    cout << "2. Solve with BFS (shortest path)\n";
    cout << "3. Solve with DFS (exploration)\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;

    if (choice == 1) playGame();
    else if (choice == 2) BFS();
    else if (choice == 3) DFS();

    return 0;
}
