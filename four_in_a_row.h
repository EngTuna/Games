#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

namespace four_in_a_row {

    inline constexpr int FIAR_ROWS = 6;
    inline constexpr int FIAR_COLS = 7;
    inline constexpr char FIAR_BLANK = '.';
    inline constexpr char FIAR_P1_SYMBOL = 'X';
    inline constexpr char FIAR_P2_SYMBOL = 'O';

    class FourInARow_Board : public bgf::Board<char> {
    private:
        int find_lowest_empty_row(int col) const;
        bool has_four_from(int start_r, int start_c, int dr, int dc, char symbol) const;

    public:
        FourInARow_Board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
    };

    class FourInARow_UI : public bgf::ConsoleUI<char> {
    public:
        FourInARow_UI();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

}