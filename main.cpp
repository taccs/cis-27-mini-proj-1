#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;



class Room { // builds out the map and what the player interacts with

private: 
    char** map; // a "double pointer" the map is an array of rows so the first * points to the first row and the second allows access to the @ symbol
    int rows;
    int cols;

public:
    Room(int r, int c) {
        rows = r;
        cols = c;

        map = new char*[rows]; // dynamic memory

        for (int i = 0; i < rows; i++) {
            map[i] = new char[cols];

            for (int j = 0; j < cols; j++) {
                if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                    map[i][j] = '#';
                } else if (rand() % 5 == 0) {
                    map[i][j] = '#';
                } else {
                    map[i][j] = ' ';
                }
            }
        }

        map[1][1] = ' ';  // player's starting position is overridden by empty space
    }

    // destructor
    ~Room() {
        for (int i = 0; i < rows; i++) {
            delete[] map[i];
        }

        delete[] map;
    }

    // checks if it selected space is a wall
    bool isWall(int r, int c) const {
        return map[r][c] == '#';
    }

    // draws the visual-- checks first for player, then creates the rest of the map
    void draw(int playerRow, int playerCol) const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == playerRow && j == playerCol) {
                    cout << '@';
                } else {
                    cout << map[i][j];
                }
            }
            cout << endl;
        }
    }
};



class Player {

private:
    int row;
    int col;

public:
    // player starting position set to (1,1); that coord will always be empty
    Player() { 
        row = 1;
        col = 1;
    }

    int getRow() const {
        return row;
    }

    int getCol() const {
        return col;
    }

    // movement 
    void move(char key, const Room& room) {
        int newRow = row;
        int newCol = col;

        // allows for wasd input 
        switch (key) {
            case 'w': newRow--; break;
            case 'a': newCol--; break;
            case 's': newRow++; break;
            case 'd': newCol++; break;
            default: return;
        }

        // stops if hit wall
        if (!room.isWall(newRow, newCol)) {
            row = newRow;
            col = newCol;
        }
    }
};



int main() {
    srand(time(nullptr)); // rng for wall generation

    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows < 3 || cols < 3) {
        cout << "Map must be at least 3 by 3." << endl;
        return 1;
    }

    Room room(rows, cols);
    Player player;

    char key;

    room.draw(player.getRow(), player.getCol());

    while (true) {
        cout << "Move (w/a/s/d) or quit (q): ";
        cin >> key;

        if (key == 'q') {
            break;
        }

        player.move(key, room);
        room.draw(player.getRow(), player.getCol());
    }

    return 0;
}