#include "sus.h"
#include <cctype>
#include <iostream>
#include <limits>

namespace sus_game {

    namespace {
        constexpr std::array<std::array<std::pair<int, int>, 3>, 8> ALL_LINES = {{
            {{{0, 0}, {0, 1}, {0, 2}}},
            {{{1, 0}, {1, 1}, {1, 2}}},
            {{{2, 0}, {2, 1}, {2, 2}}},
            {{{0, 0}, {1, 0}, {2, 0}}},
            {{{0, 1}, {1, 1}, {2, 1}}},
            {{{0, 2}, {1, 2}, {2, 2}}},
            {{{0, 0}, {1, 1}, {2, 2}}},
            {{{0, 2}, {1, 1}, {2, 0}}}
        }};
    }

    SUS_Board::SUS_Board()
        : bgf::Board<char>(SUS_ROWS, SUS_COLS, SUS_BLANK) {
    }

    int SUS_Board::evaluate_new_sequences(char placed_symbol) {
        int newly_completed = 0;
        for (size_t idx = 0; idx < ALL_LINES.size(); ++idx) {
            if (line_owner[idx] != 0) continue;

            const auto& line = ALL_LINES[idx];
            char c0 = board[line[0].first][line[0].second];
            char c1 = board[line[1].first][line[1].second];
            char c2 = board[line[2].first][line[2].second];

            if (c0 == 'S' && c1 == 'U' && c2 == 'S') {
                ++newly_completed;
                if (placed_symbol == 'S') {
                    line_owner[idx] = 1;
                    ++score_s;
                }
                else {
                    line_owner[idx] = 2;
                    ++score_u;
                }
            }
        }
        return newly_completed;
    }

    int SUS_Board::get_score_for_symbol(char symbol) const {
        return (symbol == 'S') ? score_s : score_u;
    }

    bool SUS_Board::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y)) return false;
        if (board[x][y] != SUS_BLANK) return false;
        if (sym != 'S' && sym != 'U') return false;

        board[x][y] = sym;
        ++n_moves;
        evaluate_new_sequences(sym);
        return true;
    }

    bool SUS_Board::is_win(const bgf::Player<char>& player) const {
        if (n_moves < SUS_ROWS * SUS_COLS) return false;

        char p_sym = player.get_symbol();
        char opp_sym = (p_sym == 'S') ? 'U' : 'S';
        return get_score_for_symbol(p_sym) > get_score_for_symbol(opp_sym);
    }

    bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
        if (n_moves < SUS_ROWS * SUS_COLS) return false;

        char p_sym = player.get_symbol();
        char opp_sym = (p_sym == 'S') ? 'U' : 'S';
        return get_score_for_symbol(p_sym) == get_score_for_symbol(opp_sym);
    }

    bool SUS_Board::game_is_over(const bgf::Player<char>& player) const {
        return n_moves >= SUS_ROWS * SUS_COLS || is_win(player) || is_lose(player) || is_draw(player);
    }

    SUS_UI::SUS_UI() : bgf::ConsoleUI<char>(1) {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> SUS_UI::setup_players() {
        std::string name1 = this->prompt_player_name("Player 1");

        char sym1 = 'S';
        std::cout << "Choose fixed letter for Player 1 ('S' or 'U') [must use same letter each turn]: ";
        while (!(std::cin >> sym1) || (sym1 != 'S' && sym1 != 'U' && sym1 != 's' && sym1 != 'u')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid letter. Enter 'S' or 'U': ";
        }
        sym1 = static_cast<char>(std::toupper(static_cast<unsigned char>(sym1)));
        char sym2 = (sym1 == 'S') ? 'U' : 'S';

        std::string name2 = this->prompt_player_name("Player 2");

        std::cout << name1 << " will always play '" << sym1 << "'.\n"
                  << name2 << " will always play '" << sym2 << "'.\n";

        return {
            std::make_shared<bgf::Player<char>>(name1, sym1, bgf::PlayerType::HUMAN),
            std::make_shared<bgf::Player<char>>(name2, sym2, bgf::PlayerType::HUMAN)
        };
    }

    std::optional<bgf::Move<char>> SUS_UI::get_human_move(const bgf::Player<char>& player) {
        if (const auto* sb = dynamic_cast<const SUS_Board*>(player.get_board_ptr())) {
            display_scores(*sb);
        }

        int r = -1, c = -1;
        std::cout << player.get_name() << " (fixed letter '" << player.get_symbol()
                  << "'), enter row (0-2) and column (0-2): ";
        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(r, c, player.get_symbol());
    }

    void SUS_UI::display_scores(const SUS_Board& board) const {
        std::cout << "Current S-U-S Scores -> 'S': " << board.get_score_s()
                  << " | 'U': " << board.get_score_u() << "\n";
    }

}