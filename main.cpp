#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "DiamondGame.h"
#include "FourByFour_Game_#7.h"
#include "Game3_5x5.h"
#include "Game4_WordXO.h"
#include "InfinityXO_Game.h"
#include "Memory_Game_#13.h"
#include "MisereGame.h"
#include "Pyramid_Game_#8.h"
#include "four_in_a_row.h"
#include "sus.h"

void clear_bad_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void play_sus() {
    auto board = std::make_shared<sus_game::SUS_Board>();
    auto ui = std::make_shared<sus_game::SUS_UI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_scores(*board);
}

void play_four_in_a_row() {
    auto board = std::make_shared<four_in_a_row::FourInARow_Board>();
    auto ui = std::make_shared<four_in_a_row::FourInARow_UI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_5x5() {
    auto board = std::make_shared<Board5x5>('.');
    auto ui = std::make_shared<UI5x5>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    std::cout << players[0]->get_name() << " (X) score: " << board->getScore('X') << "\n";
    std::cout << players[1]->get_name() << " (O) score: " << board->getScore('O') << "\n";
}

void play_word_xo() {
    auto board = std::make_shared<WordBoard>("dic.txt", '.');
    auto ui = std::make_shared<WordUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_misere() {
    MisereBoard board('.');
    char currentPlayer = 'X';

    std::cout << "\n=== Misere Tic-Tac-Toe ===\n";
    std::cout << "Rule: Making 3 in a row makes YOU lose!\n";

    while (true) {
        board.display();
        int r = -1;
        int c = -1;
        std::cout << "Player " << currentPlayer << ", enter row and col (0-2): ";
        if (!(std::cin >> r >> c)) {
            clear_bad_input();
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        if (!board.placeMark(r, c, currentPlayer)) {
            std::cout << "Invalid move, try again.\n";
            continue;
        }
        if (board.isLose(currentPlayer)) {
            board.display();
            char winner = (currentPlayer == 'X') ? 'O' : 'X';
            std::cout << "Player " << currentPlayer << " made 3 in a row and loses! Player "
                      << winner << " wins!\n";
            break;
        }
        if (board.isDraw()) {
            board.display();
            std::cout << "Board is full with no 3-in-a-row. It's a draw!\n";
            break;
        }
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

void play_diamond() {
    DiamondBoard board('.', '#');
    char currentPlayer = 'X';

    std::cout << "\n=== Diamond Tic-Tac-Toe ===\n";
    std::cout << "Win condition: Line of 3 AND line of 4 in two different directions.\n";

    while (true) {
        board.display();
        int r = -1;
        int c = -1;
        std::cout << "Player " << currentPlayer << ", enter row and col (0-4): ";
        if (!(std::cin >> r >> c)) {
            clear_bad_input();
            std::cout << "Invalid input. Try again.\n";
            continue;
        }
        if (!board.placeMark(r, c, currentPlayer)) {
            std::cout << "Invalid move (must be empty cell inside diamond '#').\n";
            continue;
        }
        if (board.isWin(currentPlayer)) {
            board.display();
            std::cout << "Player " << currentPlayer << " wins!\n";
            break;
        }
        if (board.isDraw()) {
            board.display();
            std::cout << "Diamond board is full. It's a draw!\n";
            break;
        }
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

void play_four_by_four() {
    auto board = std::make_shared<FourByFourBoard>();
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    ui->display_board_matrix(board->get_display_matrix());

    while (engine.get_status() == bgf::GameStatus::IN_PROGRESS) {
        const bgf::Player<char>& active = engine.get_current_player();
        if (board->get_valid_moves(active.get_symbol()).empty()) {
            ui->display_message(active.get_name() + " has no valid moves. Draw!");
            return;
        }
        if (active.get_type() == bgf::PlayerType::HUMAN) {
            std::optional<bgf::Move<char>> move = ui->get_human_move(active);
            while (!move || !engine.submit_move(*move)) {
                ui->display_message("Invalid move. Try again.");
                move = ui->get_human_move(active);
            }
        } else {
            if (!engine.step_ai()) {
                ui->display_message(active.get_name() + " has no valid moves. Draw!");
                return;
            }
        }
        ui->display_board_matrix(board->get_display_matrix());
    }
    ui->display_message(engine.get_status_message());
}

void play_pyramid() {
    auto board = std::make_shared<PyramidBoard>();
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_numerical_xo() {
    int board[3][3] = { 0 };
    int odd[5] = { 1, 3, 5, 7, 9 };
    int even[4] = { 2, 4, 6, 8 };
    int turn = 1;
    int moves = 0;

    std::cout << "\n=== Numerical Tic-Tac-Toe ===\n";
    while (true) {
        std::cout << "\nBoard:\n";
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                std::cout << board[r][c] << (c < 2 ? " | " : "");
            }
            std::cout << "\n";
            if (r < 2) std::cout << "---------\n";
        }

        std::cout << "Player 1 (Odd): ";
        for (int i = 0; i < 5; ++i) {
            if (odd[i] != 0) std::cout << odd[i] << " ";
        }
        std::cout << "\nPlayer 2 (Even): ";
        for (int i = 0; i < 4; ++i) {
            if (even[i] != 0) std::cout << even[i] << " ";
        }
        std::cout << "\n";

        int r = -1;
        int c = -1;
        int num = -1;
        std::cout << "Player " << turn << " (row col num, 0-2): ";
        if (!(std::cin >> r >> c >> num)) {
            clear_bad_input();
            std::cout << "Invalid input!\n";
            continue;
        }
        if (r < 0 || r > 2 || c < 0 || c > 2 || board[r][c] != 0) {
            std::cout << "Invalid cell!\n";
            continue;
        }

        bool found = false;
        if (turn == 1) {
            for (int i = 0; i < 5; ++i) {
                if (odd[i] == num) {
                    odd[i] = 0;
                    found = true;
                    break;
                }
            }
        } else {
            for (int i = 0; i < 4; ++i) {
                if (even[i] == num) {
                    even[i] = 0;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            std::cout << "Invalid or already used number!\n";
            continue;
        }

        board[r][c] = num;
        ++moves;

        bool win = false;
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] && board[i][1] && board[i][2] &&
                board[i][0] + board[i][1] + board[i][2] == 15) win = true;
            if (board[0][i] && board[1][i] && board[2][i] &&
                board[0][i] + board[1][i] + board[2][i] == 15) win = true;
        }
        if (board[0][0] && board[1][1] && board[2][2] &&
            board[0][0] + board[1][1] + board[2][2] == 15) win = true;
        if (board[0][2] && board[1][1] && board[2][0] &&
            board[0][2] + board[1][1] + board[2][0] == 15) win = true;

        if (win || moves == 9) {
            std::cout << "\nBoard:\n";
            for (int rr = 0; rr < 3; ++rr) {
                for (int cc = 0; cc < 3; ++cc) {
                    std::cout << board[rr][cc] << (cc < 2 ? " | " : "");
                }
                std::cout << "\n";
                if (rr < 2) std::cout << "---------\n";
            }
            if (win) {
                std::cout << "\nPlayer " << turn << " wins!\n";
            } else {
                std::cout << "\nDraw!\n";
            }
            break;
        }
        turn = (turn == 1) ? 2 : 1;
    }
}

void play_infinity_xo() {
    auto board = std::make_shared<InfinityXOBoard>();
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_memory() {
    auto board = std::make_shared<MemoryBoard>();
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_message("Final board revealed:");
    ui->display_board_matrix(board->get_board_matrix());
}

int main() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===== Board Games Menu =====\n";
        std::cout << "1. SUS\n";
        std::cout << "2. Four-in-a-Row\n";
        std::cout << "3. 5x5 Tic-Tac-Toe\n";
        std::cout << "4. Word Tic-Tac-Toe\n";
        std::cout << "5. Misere Tic-Tac-Toe\n";
        std::cout << "6. Diamond Tic-Tac-Toe\n";
        std::cout << "7. 4x4 Tic-Tac-Toe\n";
        std::cout << "8. Pyramid Tic-Tac-Toe\n";
        std::cout << "9. Numerical Tic-Tac-Toe\n";
        std::cout << "10. Infinity Tic-Tac-Toe\n";
        std::cout << "11. Memory Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose a game: ";

        if (!(std::cin >> choice)) {
            clear_bad_input();
            choice = -1;
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            play_sus();
            break;
        case 2:
            play_four_in_a_row();
            break;
        case 3:
            play_5x5();
            break;
        case 4:
            play_word_xo();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            play_four_by_four();
            break;
        case 8:
            play_pyramid();
            break;
        case 9:
            play_numerical_xo();
            break;
        case 10:
            play_infinity_xo();
            break;
        case 11:
            play_memory();
            break;
        case 0:
            std::cout << "Goodbye.\n";
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
