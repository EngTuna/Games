#pragma once

#include "BoardGame_Framework.h"
#include <string>
#include <vector>

class FourByFourBoard : public bgf::Board<char> {
private:
    char emptyCell = ' ';

    bool is_adjacent_step(int fx, int fy, int tx, int ty) const;
    bool has_three_in_a_row(char s) const;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};