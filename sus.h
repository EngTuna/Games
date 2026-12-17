#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

namespace sus_game {

    inline constexpr int SUS_ROWS = 3;
    inline constexpr int SUS_COLS = 3;
    inline constexpr char SUS_BLANK = '.';

    class SUS_Board : public bgf::Board<char> {
    private:
        int score_s = 0;
        int score_u = 0;
        std::array<int, 8> line_owner{};

        int evaluate_new_sequences(char placed_symbol);
        int get_score_for_symbol(char symbol) const;

    public:
        SUS_Board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        bool game_is_over(const bgf::Player<char>& player) const override;

        int get_score_s() const { return score_s; }
        int get_score_u() const { return score_u; }
    };

    class SUS_UI : public bgf::ConsoleUI<char> {
    public:
        SUS_UI();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
        void display_scores(const SUS_Board& board) const;
    };

}