#include <iostream> 
#include <vector> 
#include <ctime> //  for the count function 
#include <cstdlib> // for the srand function
#include <iomanip> // for the formatting of the grid

using namespace std;

int SIZE; // these are global variables which will store the of the grid and the number of mines 
int MINES;

void Grid() { // Grid function
    cout << "Make your own grid depending on your abilities" << endl; // asking users to decide the size of their grid and how many mines they want
    cout << "Enter the size of the grid: ";
    cin >> SIZE;

    cout << "Enter the number of mines: ";
    cin >> MINES;
    cout << " In this game enter a set of coordinates and then choose wheather you want to reveal , flag or to unflag the chosen cells ";
}

vector<vector<char>> grid; // for M = mines , F = flag 
vector<vector<bool>> revealed; // to track which cells have been revealed 
vector<pair<int, int>> directions = { {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1} };
vector<vector<bool>> flagged.

void print_Grid(bool reveal_Mines = false) { // determines if the mine should be revealed or not
    cout << setw(3) << " "; // setw is used to set a width for the cells 
    for (int i = 0; i < SIZE; ++i) { 
        cout << setw(2) << i;
    }
    cout << endl;
    for (int i = 0; i < SIZE; ++i) {
        cout << setw(2) << i;
        for (int j = 0; j < SIZE; ++j) {
            if (flagged[i][j]) {
                cout << setw(2) << 'F'; // Display flagged cells with 'F'
            }
            else if (grid[i][j] == 'M' && !reveal_Mines) {
                cout << setw(2) << "-";
            }
            else {
                cout << setw(2) << grid[i][j];
            }
        }
        cout << endl;
    }
}

bool isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void place_Mines() { 
    srand(time(nullptr)); // a random number generator 
    for (int i = 0; i < MINES; ++i) { 
        int x = rand() % SIZE; // random coordinates are generaed using the rand() 
        int y = rand() % SIZE;
        if (grid[x][y] != 'M') {
            grid[x][y] = 'M';
        }
        else {
            --i; // if there is already a mine then the counter is decremented so no 2 mines are at the same place
        }
    }
}

int countAdjacentMines(int x, int y) {
    int count = 0; // to count the number of adjacent mines 
    for (const auto& dir : directions) { // iterates each direction stored in the directions array or container
        int newX = x + dir.first;// the new coordinates 
        int newY = y + dir.second;
        if (isValid(newX, newY) && grid[newX][newY] == 'M') { 
            ++count;
        }
    }
    return count;
}

void reveal_Empty_Cells(int x, int y) { // 
    if (!isValid(x, y) || revealed[x][y] || grid[x][y] == 'M') { // if the cell is not revealed , revealed or has a mine return
        return;
    }
    revealed[x][y] = true; // sets the current cells as revealed ( by putting the revealed array to true
    int count = countAdjacentMines(x, y);
    grid[x][y] = count + '0';//it updates the display of the current cell in the grid to show the count of adjacent 
    if (count == 0) {
        for (const auto& dir : directions) { // iterates each direction stored in the directions vector 
            reveal_Empty_Cells(x + dir.first, y + dir.second);
        }
    }
}

/*void flag(int row, int col) {
    if (!revealed[row][col]) {
        flagged[row][col] = !flagged[row][col]; // Toggle flag status
    }
}*/

void flag(int row, int col) {
    if (!revealed[row][col]) {
        flagged[row][col] = !flagged[row][col]; // Toggle flag status
    }
    else if (flagged[row][col]) {
        flagged[row][col] = false; // Unflag the cell if already flagged
    }
}

bool isGameWon() { // 
    int safeCells = SIZE * SIZE - MINES; // calculates the total number of safe cell
    int revealedSafeCells = 0; // inititalise the variable to 0 
    for (int i = 0; i < SIZE; ++i) { // nested loop
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] != '-' && grid[i][j] != 'M') { // check if cell is hidden or flaged 
                ++revealedSafeCells;
            }
        }
    }
    return revealedSafeCells == safeCells;
}

int main() {
    Grid();
    grid = vector<vector<char>>(SIZE, vector<char>(SIZE, '-'));
    revealed = vector<vector<bool>>(SIZE, vector<bool>(SIZE, false));
    flagged = vector<vector<bool>>(SIZE, vector<bool>(SIZE, false)); // Initialize flagged vector

    place_Mines();

    while (true) {
        print_Grid(); // print the grid

        int x, y;
        cout << "Enter coordinates with a space between to uncover a cell (y x): ";
        cin >> x >> y;

        if (!isValid(x, y) || revealed[x][y]) {
            cout << "Invalid coordinates or cell already revealed !" << endl;
            continue; // validate the coordinates
        }

        char action;
        cout << "Enter 'f' to flag, 'r' to reveal . If you need to unflag a flagged cell simply enter the cell coordinates of the f;agged cell and enter f again : ";
        cin >> action;
        if (action == 'f') {
            flag(x, y);
            continue; // ask user for reveal , flag or unflag
        }

        if (grid[x][y] == 'M') {
            cout << "Game Over! You have hit a mine." << endl;
            print_Grid(true); // reveal all cells including mines
            break;
        }
        else {
            reveal_Empty_Cells(x, y); // reveal the empty cells 
            if (isGameWon()) {
                cout << "Congratulations! You have won the game." << endl;
                print_Grid(true);
                break;
            }
        }
    } 

    return 0;
}

