#include <iostream>
#include <memory>
#include <limits>
#include "BoardGame_Framework.h"
#include "InfinityXO_Game.h"

using namespace std;

// --- Game 9 (Numerical Tic-Tac-Toe) Function ---
void playNumericalTicTacToe() {
    int board[3][3] = {0};
    int odd[5] = {1, 3, 5, 7, 9};
    int even[4] = {2, 4, 6, 8};
    int turn = 1;
    int moves = 0;

    cout << "\n=== Numerical Tic-Tac-Toe ===\n";
    cout << "Goal: Get 3 numbers in a row, column, or diagonal that sum to 15.\n";

    while (true) {
        cout << "\nBoard:\n";
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                cout << board[r][c] << (c < 2 ? " | " : "");
            }
            cout << "\n";
            if (r < 2) cout << "---------\n";
        }

        cout << "Player 1 (Odd): ";
        for (int i = 0; i < 5; i++) if (odd[i] != 0) cout << odd[i] << " ";
        cout << "\nPlayer 2 (Even): ";
        for (int i = 0; i < 4; i++) if (even[i] != 0) cout << even[i] << " ";
        cout << "\n";

        int r, c, num;
        cout << "Player " << turn << " (row col num, 0-2): ";
        if (!(cin >> r >> c >> num)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input format! Enter three numbers.\n";
            continue;
        }

        if (r < 0 || r > 2 || c < 0 || c > 2 || board[r][c] != 0) {
            cout << "Invalid cell!\n";
            continue;
        }

        bool found = false;
        if (turn == 1) {
            for (int i = 0; i < 5; i++) {
                if (odd[i] == num) { odd[i] = 0; found = true; break; }
            }
        } else {
            for (int i = 0; i < 4; i++) {
                if (even[i] == num) { even[i] = 0; found = true; break; }
            }
        }

        if (!found) {
            cout << "Invalid or already used number!\n";
            continue;
        }

        board[r][c] = num;
        moves++;

        bool win = false;
        for (int i = 0; i < 3; i++) {
            if (board[i][0] && board[i][1] && board[i][2] &&
                board[i][0] + board[i][1] + board[i][2] == 15) win = true;
            if (board[0][i] && board[1][i] && board[2][i] &&
                board[0][i] + board[1][i] + board[2][i] == 15) win = true;
        }
        if (board[0][0] && board[1][1] && board[2][2] &&
            board[0][0] + board[1][1] + board[2][2] == 15) win = true;
        if (board[0][2] && board[1][1] && board[2][0] &&
            board[0][2] + board[1][1] + board[2][0] == 15) win = true;

        if (win) {
            cout << "\nPlayer " << turn << " wins!\n";
            break;
        }

        if (moves == 9) {
            cout << "\nDraw!\n";
            break;
        }

        turn = (turn == 1) ? 2 : 1;
    }
}

// --- Infinity X-O Launcher ---
void playInfinityXO() {
    cout << "\n=== Infinity X-O ===\n";
    cout << "Note: Only the last 6 moves remain on the board!\n";

    auto board = make_unique<InfinityXOBoard>();
    auto ui = make_unique<InfinityXOConsoleUI>();

    // Setup players using your BoardGame_Framework
    // Note: Adjust player creation if your framework uses a specific factory/setup method
    string name1, name2;
    int type1, type2;

    cout << "Enter Player 1 (X) name: ";
    cin >> name1;
    cout << "Choose Player 1 type (1: Human, 2: Random Computer): ";
    cin >> type1;

    cout << "Enter Player 2 (O) name: ";
    cin >> name2;
    cout << "Choose Player 2 type (1: Human, 2: Random Computer): ";
    cin >> type2;

    bgf::PlayerType p1Type = (type1 == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
    bgf::PlayerType p2Type = (type2 == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;

    auto p1 = make_unique<bgf::Player<char>>(name1, 'X', p1Type);
    auto p2 = make_unique<bgf::Player<char>>(name2, 'O', p2Type);

    bgf::GameManager<char> game(board.get(), p1.get(), p2.get(), ui.get());
    game.run();
}

// --- Main Menu ---
int main() {
    int choice = 0;

    while (true) {
        cout << "\n====================================\n";
        cout << "         BOARD GAME ARCADE          \n";
        cout << "====================================\n";
        cout << "1. Play Numerical Tic-Tac-Toe (Game 9)\n";
        cout << "2. Play Infinity X-O\n";
        cout << "3. Exit\n";
        cout << "Enter your choice (1-3): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 3.\n";
            continue;
        }

        switch (choice) {
            case 1:
                playNumericalTicTacToe();
                break;
            case 2:
                playInfinityXO();
                break;
            case 3:
                cout << "Thanks for playing! Goodbye.\n";
                return 0;
            default:
                cout << "Invalid choice. Please select 1, 2, or 3.\n";
        }
    }

    return 0;
}