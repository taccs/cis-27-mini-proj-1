#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <iostream>

class Room {
private:
    int rows;
    int columns;
    char* map;

    std::size_t index(int row, int column) const {
        return static_cast<std::size_t>(row) * columns + column;
    }

public:
    Room(int rows, int columns)
        : rows(rows),
          columns(columns),
          map(new char[static_cast<std::size_t>(rows) * columns]) {
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                bool border = row == 0 || row == rows - 1 ||
                              column == 0 || column == columns - 1;

                bool startingArea = (row == 1 && column <= 2) ||
                                    (column == 1 && row <= 2);

                bool interiorWall = !startingArea &&
                    ((row == rows - 2 && column == columns - 2) ||
                     std::rand() % 5 == 0);

                map[index(row, column)] = (border || interiorWall) ? '#' : ' ';
            }
        }
    }

    ~Room() {
        delete[] map;
    }

    Room(const Room&) = delete;
    Room& operator=(const Room&) = delete;

    bool isWall(int row, int column) const {
        if (row < 0 || row >= rows || column < 0 || column >= columns) {
            return true;
        }

        return map[index(row, column)] == '#';
    }

    void draw(int playerRow, int playerColumn) const {
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (row == playerRow && column == playerColumn) {
                    std::cout << '@';
                } else {
                    std::cout << map[index(row, column)];
                }
            }
            std::cout << '\n';
        }
    }
};

class Player {
private:
    int row = 1;
    int column = 1;

public:
    int getRow() const {
        return row;
    }

    int getColumn() const {
        return column;
    }

    void move(char key, const Room& room) {
        int nextRow = row;
        int nextColumn = column;

        switch (key) {
            case 'w': --nextRow; break;
            case 'a': --nextColumn; break;
            case 's': ++nextRow; break;
            case 'd': ++nextColumn; break;
            default: return;
        }

        if (!room.isWall(nextRow, nextColumn)) {
            row = nextRow;
            column = nextColumn;
        }
    }
};

int main() {
    int rows;
    int columns;

    std::cout << "Enter the number of rows and columns (at least 3 each): ";
    if (!(std::cin >> rows >> columns) || rows < 3 || columns < 3) {
        std::cout << "Please enter two whole numbers of at least 3.\n";
        return 1;
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Room room(rows, columns);
    Player player;

    room.draw(player.getRow(), player.getColumn());

    char key;
    while (true) {
        std::cout << "Move (w/a/s/d) or quit (q): ";
        if (!(std::cin >> key) || key == 'q') {
            break;
        }

        if (key == 'w' || key == 'a' || key == 's' || key == 'd') {
            player.move(key, room);
            room.draw(player.getRow(), player.getColumn());
        } else {
            std::cout << "Use w, a, s, d, or q.\n";
        }
    }

    return 0;
}