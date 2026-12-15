#include <iostream>
#include "MisereGame.h"

using namespace std;

int main() {
    MisereBoard board('.');
    char currentPlayer = 'X';

    cout << "=== Misere Tic Tac Toe ===\n";
    cout << "Rule: Making 3 in a row makes YOU LOSE!\n";

    while (true) {
        board.display();
        int r, c;
        cout << "Player " << currentPlayer << ", enter row and col (0-2): ";
        cin >> r >> c;

        if (!board.placeMark(r, c, currentPlayer)) {
            cout << "Invalid move, try again.\n";
            continue;
        }

        if (board.isLose(currentPlayer)) {
            board.display();
            cout << "Player " << currentPlayer << " made 3 in a row and LOSES! ";
            cout << "Player " << (currentPlayer == 'X' ? 'O' : 'X') << " WINS!\n";
            break;
        }

        if (board.isDraw()) {
            board.display();
            cout << "Board is full with no 3-in-a-row. It's a DRAW!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}