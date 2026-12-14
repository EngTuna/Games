#include "Pyramid_Game_#8.h"
#include <iostream>

using namespace std;

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, '#') {
    board[0][2] = emptyCell;

    board[1][1] = emptyCell;
    board[1][2] = emptyCell;
    board[1][3] = emptyCell;

    for (int c = 0; c < 5; c++) {
        board[2][c] = emptyCell;
    }
}

bool PyramidBoard::is_pyramid_cell(int r, int c) const {
    if (r == 0) return (c == 2);
    if (r == 1) return (c >= 1 && c <= 3);
    if (r == 2) return (c >= 0 && c <= 4);
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || !is_pyramid_cell(r, c)) {
        return false;
    }
    if (board[r][c] != emptyCell) {
        return false;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;
    if (board[2][0] == s && board[2][1] == s && board[2][2] == s) return true;
    if (board[2][1] == s && board[2][2] == s && board[2][3] == s) return true;
    if (board[2][2] == s && board[2][3] == s && board[2][4] == s) return true;

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return (n_moves >= 9);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (is_pyramid_cell(r, c) && board[r][c] == emptyCell) {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(2) {}

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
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

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << ") enter row (0-2) and col (0-4): ";

    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}