#include <bits/stdc++.h>
using namespace std;

class Board { 
    vector<vector<char>> grid;

public:
    Board() {
        char num = '1';
        grid = vector<vector<char>>(3, vector<char>(3));
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                grid[i][j] = num++;
    }

    void display() {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            cout << " ";
            for (int j = 0; j < 3; j++) {
                cout << grid[i][j];
                if (j < 2) cout << " | ";
            }
            cout << "\n";
            if (i < 2) cout << "---+---+---\n";
        }
        cout << "\n";
    }

    bool placeMove(int choice, char symbol) {
        if (choice < 1 || choice > 9)
            return false;

        int r = (choice - 1) / 3;
        int c = (choice - 1) % 3;

        if (grid[r][c] == 'X' || grid[r][c] == 'O')
            return false;

        grid[r][c] = symbol;
        return true;
    }

    bool checkWin(char s) {
        for (int i = 0; i < 3; i++) {
            if (grid[i][0] == s && grid[i][1] == s && grid[i][2] == s)
                return true;
            if (grid[0][i] == s && grid[1][i] == s && grid[2][i] == s)
                return true;
        }
        if (grid[0][0] == s && grid[1][1] == s && grid[2][2] == s)
            return true;
        if (grid[0][2] == s && grid[1][1] == s && grid[2][0] == s)
            return true;

        return false;
    }

    bool isFull() {
        for (auto &row : grid)
            for (char c : row)
                if (c != 'X' && c != 'O')
                    return false;
        return true;
    }
};

class Game {
    Board board;
    char currentPlayer;

public:
    Game() {
        currentPlayer = 'X';
    }

    void start() {
        while (true) {
            board.display();
            cout << "Player " << currentPlayer << ", enter a number (1-9): ";

            int choice;
            cin >> choice;

            if (!board.placeMove(choice, currentPlayer)) {
                cout << "Invalid move. Try again.\n";
                continue;
            }

            if (board.checkWin(currentPlayer)) {
                board.display();
                cout << "Player " << currentPlayer << " wins!\n";
                break;
            }

            if (board.isFull()) {
                board.display();
                cout << "Game Draw!\n";
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
};

int main() {
    Game game;
    game.start();
    return 0;
}
