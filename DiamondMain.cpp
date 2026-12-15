#include <iostream>
#include "DiamondGame.h"

using namespace std;

int main() {
    DiamondBoard board('.', '#');
    char currentPlayer = 'X';

    cout << "=== Diamond Tic-Tac-Toe ===\n";
    cout << "Win condition: Line of 3 AND line of 4 in two different directions.\n";

    while (true) {
        board.display();
        int r, c;
        cout << "Player " << currentPlayer << ", enter row and col (0-4): ";
        cin >> r >> c;

        if (!board.placeMark(r, c, currentPlayer)) {
            cout << "Invalid move (must be empty cell inside diamond '#').\n";
            continue;
        }

        if (board.isWin(currentPlayer)) {
            board.display();
            cout << "Player " << currentPlayer << " WINS!\n";
            break;
        }

        if (board.isDraw()) {
            board.display();
            cout << "Diamond board is full. It's a DRAW!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}