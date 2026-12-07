

#include "BoardGame_Framework.h"
#include <iostream>
#include <string>
#include <vector>
#include <optional>

using namespace std;

class InfinityXOBoard : public bgf::Board<char> {
private:
    char grid[3][3];
    vector<int> rowsHistory;
    vector<int> colsHistory;
    int movesPlayed;

public:
    InfinityXOBoard();

    bool update_board(const bgf::Move<char>& move);
    bool is_win(char sym) const;
    bool is_draw() const;

    vector<vector<char>> get_board_matrix() const;
    vector<bgf::Move<char>> get_valid_moves(char sym) const;
};

class InfinityXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player);
    void display_message(const string& msg);
    void display_board_matrix(const vector<vector<char>>& matrix);
};