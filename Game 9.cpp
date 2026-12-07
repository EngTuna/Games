#include <iostream>
using namespace std;

int main() {
    int board[3][3] = {0};
    int odd[5] = {1, 3, 5, 7, 9};
    int even[4] = {2, 4, 6, 8};
    int turn = 1;
    int moves = 0;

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
        cin >> r >> c >> num;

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

    return 0;
}