#include "FourByFour_Game_#7.h"
#include <cmath>
#include <iostream>

using namespace std;

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, ' ') {
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::is_adjacent_step(int fx, int fy, int tx, int ty) const {
    int dx = abs(tx - fx);
    int dy = abs(ty - fy);
    return (dx + dy == 1);
}

bool FourByFourBoard::has_three_in_a_row(char s) const {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c <= 1; c++) {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s) {
                return true;
            }
        }
    }

    for (int c = 0; c < 4; c++) {
        for (int r = 0; r <= 1; r++) {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; r++) {
        for (int c = 0; c <= 1; c++) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; r++) {
        for (int c = 2; c < 4; c++) {
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    pair<int, int> from = move.get_origin().value();
    int fx = from.first;
    int fy = from.second;
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }
    if (board[fx][fy] != sym) {
        return false;
    }
    if (board[tx][ty] != emptyCell) {
        return false;
    }
    if (!is_adjacent_step(fx, fy, tx, ty)) {
        return false;
    }

    board[fx][fy] = emptyCell;
    board[tx][ty] = sym;
    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    int dr[4] = { -1, 1, 0, 0 };
    int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol) {
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == emptyCell) {
                        moves.push_back(bgf::Move<char>(nr, nc, symbol, r, c));
                    }
                }
            }
        }
    }

    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(2) {}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    string n1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType t1 = prompt_player_type("Player 1 (X)");

    string n2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType t2 = prompt_player_type("Player 2 (O)");

    shared_ptr<bgf::Player<char>> p1;
    if (t1 == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(n1, 'X');
    }
    else if (t1 == bgf::PlayerType::AI) {
        cout << "Smart AI is not available. Switching to Random Computer.\n";
        p1 = make_shared<bgf::RandomPlayer<char>>(n1, 'X');
    }
    else {
        p1 = make_shared<bgf::Player<char>>(n1, 'X', bgf::PlayerType::HUMAN);
    }

    shared_ptr<bgf::Player<char>> p2;
    if (t2 == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(n2, 'O');
    }
    else if (t2 == bgf::PlayerType::AI) {
        cout << "Smart AI is not available. Switching to Random Computer.\n";
        p2 = make_shared<bgf::RandomPlayer<char>>(n2, 'O');
    }
    else {
        p2 = make_shared<bgf::Player<char>>(n2, 'O', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    cout << "Enter piece to move [from_row from_col] (0-3): ";
    if (!(cin >> fx >> fy)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    cout << "Enter target cell [to_row to_col] (0-3): ";
    if (!(cin >> tx >> ty)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}