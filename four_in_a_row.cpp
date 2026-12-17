#include "four_in_a_row.h"
#include <iostream>
#include <limits>

namespace four_in_a_row {

    FourInARow_Board::FourInARow_Board()
        : bgf::Board<char>(FIAR_ROWS, FIAR_COLS, FIAR_BLANK) {
    }

    int FourInARow_Board::find_lowest_empty_row(int col) const {
        if (col < 0 || col >= columns) return -1;
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][col] == FIAR_BLANK) {
                return r;
            }
        }
        return -1;
    }

    bool FourInARow_Board::has_four_from(int start_r, int start_c, int dr, int dc, char symbol) const {
        for (int k = 0; k < 4; ++k) {
            int r = start_r + k * dr;
            int c = start_c + k * dc;
            if (!in_bounds(r, c) || board[r][c] != symbol) {
                return false;
            }
        }
        return true;
    }

    bool FourInARow_Board::update_board(const bgf::Move<char>& move) {
        int col = move.get_y();
        char sym = move.get_symbol();
        if (sym != FIAR_P1_SYMBOL && sym != FIAR_P2_SYMBOL) return false;

        int target_row = find_lowest_empty_row(col);
        if (target_row < 0) return false;

        if (move.get_x() >= 0 && move.get_x() < rows && move.get_x() != target_row) {
            if (board[move.get_x()][col] != FIAR_BLANK) return false;
        }

        board[target_row][col] = sym;
        ++n_moves;
        return true;
    }

    bool FourInARow_Board::is_win(const bgf::Player<char>& player) const {
        char sym = player.get_symbol();
        constexpr std::array<std::pair<int, int>, 4> directions = {{
            {0, 1},
            {1, 0},
            {1, 1},
            {1, -1}
        }};

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] != sym) continue;
                for (const auto& [dr, dc] : directions) {
                    if (has_four_from(r, c, dr, dc, sym)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool FourInARow_Board::is_draw(const bgf::Player<char>& player) const {
        return !is_win(player) && n_moves >= FIAR_ROWS * FIAR_COLS;
    }

    FourInARow_UI::FourInARow_UI() : bgf::ConsoleUI<char>(1) {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARow_UI::setup_players() {
        std::string name1 = this->prompt_player_name("Player 1 ('X')");
        std::string name2 = this->prompt_player_name("Player 2 ('O')");

        return {
            std::make_shared<bgf::Player<char>>(name1, FIAR_P1_SYMBOL, bgf::PlayerType::HUMAN),
            std::make_shared<bgf::Player<char>>(name2, FIAR_P2_SYMBOL, bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>> FourInARow_UI::get_human_move(const bgf::Player<char>& player) {
        int col = -1;
        std::cout << player.get_name() << " ('" << player.get_symbol()
                  << "'), enter column (0-" << (FIAR_COLS - 1) << "): ";
        if (!(std::cin >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(0, col, player.get_symbol());
    }

}