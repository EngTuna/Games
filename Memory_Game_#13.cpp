#include "Memory_Game_#13.h"
#include <iostream>

using namespace std;

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3) {
        return false;
    }
    if (board[r][c] != ' ') {
        return false;
    }

    board[r][c] = sym;
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    return n_moves >= 9;
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == ' ') {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> shown(3, vector<char>(3, ' '));

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] != ' ') {
                shown[r][c] = '?';
            }
        }
    }

    return shown;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(2) {}

array<shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

    shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else if (type1 == bgf::PlayerType::AI) {
        cout << "Smart AI is not available. Switching to Random Computer.\n";
        p1 = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else {
        p1 = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }

    shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else if (type2 == bgf::PlayerType::AI) {
        cout << "Smart AI is not available. Switching to Random Computer.\n";
        p2 = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else {
        p2 = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << ") enter row and col (0-2): ";

    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}