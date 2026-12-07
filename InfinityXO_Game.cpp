#include "InfinityXO_Game.h"
#include <iostream>
using namespace std;

InfinityXOBoard::InfinityXOBoard() {
    movesPlayed = 0;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grid[i][j] = ' ';
        }
    }
}

bool InfinityXOBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3) {
        return false;
    }

    if (grid[r][c] != ' ') {
        return false;
    }

    grid[r][c] = sym;
    rowsHistory.push_back(r);
    colsHistory.push_back(c);
    movesPlayed++;

    if (movesPlayed > 6) {
        int oldR = rowsHistory[0];
        int oldC = colsHistory[0];
        grid[oldR][oldC] = ' ';

        rowsHistory.erase(rowsHistory.begin());
        colsHistory.erase(colsHistory.begin());
    }

    return true;
}

bool InfinityXOBoard::is_win(char sym) const {
    for (int i = 0; i < 3; i++) {
        if (grid[i][0] == sym && grid[i][1] == sym && grid[i][2] == sym) {
            return true;
        }
        if (grid[0][i] == sym && grid[1][i] == sym && grid[2][i] == sym) {
            return true;
        }
    }

    if (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym) {
        return true;
    }

    if (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym) {
        return true;
    }

    return false;
}

bool InfinityXOBoard::is_draw() const {
    return false;
}

vector<vector<char>> InfinityXOBoard::get_board_matrix() const {
    vector<vector<char>> mat(3, vector<char>(3, ' '));

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            mat[i][j] = grid[i][j];
        }
    }

    return mat;
}

vector<bgf::Move<char>> InfinityXOBoard::get_valid_moves(char sym) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, sym));
            }
        }
    }

    return moves;
}

optional<bgf::Move<char>> InfinityXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0 to 2): ";
    cin >> r >> c;
    return bgf::Move<char>(r, c, player.get_symbol());
}

void InfinityXOConsoleUI::display_message(const string& msg) {
    cout << msg << endl;
}

void InfinityXOConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) {
    cout << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matrix[i][j] == ' ') {
                cout << " . ";
            } else {
                cout << " " << matrix[i][j] << " ";
            }
            if (j < 2) {
                cout << "|";
            }
        }
        cout << endl;
        if (i < 2) {
            cout << "---+---+---" << endl;
        }
    }
    cout << endl;
}