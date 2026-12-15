#include "FourInRow_Game.h"

#include <iostream>
#include <limits>
#include <utility>

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

char FourInRowBoard::other_symbol(char symbol) const {
    return symbol == 'X' ? 'O' : 'X';
}

std::optional<int> FourInRowBoard::get_drop_row(int column) const {
    if (column < 0 || column >= columns) return std::nullopt;

    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][column] == BLANK) return row;
    }
    return std::nullopt;
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if ((symbol != 'X' && symbol != 'O') || symbol != next_symbol) return false;
    if (!in_bounds(row, column)) return false;

    const std::optional<int> drop_row = get_drop_row(column);
    if (!drop_row || row != *drop_row) return false;

    board[row][column] = symbol;
    ++n_moves;
    next_symbol = other_symbol(symbol);
    return true;
}

bool FourInRowBoard::has_four(char symbol) const {
    constexpr int directions[4][2] = {
        { 0, 1 },   // horizontal
        { 1, 0 },   // vertical
        { 1, 1 },   // diagonal down-right
        { 1, -1 }   // diagonal down-left
    };

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != symbol) continue;

            for (const auto& direction : directions) {
                const int end_row = row + 3 * direction[0];
                const int end_column = column + 3 * direction[1];
                if (!in_bounds(end_row, end_column)) continue;

                bool connected = true;
                for (int step = 1; step < 4; ++step) {
                    const int check_row = row + step * direction[0];
                    const int check_column = column + step * direction[1];
                    if (board[check_row][check_column] != symbol) {
                        connected = false;
                        break;
                    }
                }
                if (connected) return true;
            }
        }
    }
    return false;
}

bool FourInRowBoard::has_any_winner() const {
    return has_four('X') || has_four('O');
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    return (player.get_symbol() == 'X' || player.get_symbol() == 'O') &&
           has_four(player.get_symbol());
}

bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return is_full() && !has_any_winner();
}

std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if ((symbol != 'X' && symbol != 'O') || symbol != next_symbol) return moves;

    for (int column = 0; column < columns; ++column) {
        const std::optional<int> row = get_drop_row(column);
        if (row) moves.emplace_back(*row, column, symbol);
    }
    return moves;
}

bool FourInRowBoard::is_full() const {
    return n_moves >= rows * columns;
}

FourInRowConsoleUI::FourInRowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInRowConsoleUI::setup_players() {
    std::string x_name = prompt_player_name("Player X");
    std::string o_name = prompt_player_name("Player O");

    return {
        std::make_shared<bgf::Player<char>>(
            std::move(x_name), 'X', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(
            std::move(o_name), 'O', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>>
FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const auto* game_board =
        dynamic_cast<const FourInRowBoard*>(player.get_board_ptr());
    if (!game_board) return std::nullopt;

    int column = 0;
    while (true) {
        std::cout << '\n' << player.get_name() << " (" << player.get_symbol()
                  << "), choose a column (0 to 6): ";

        if (std::cin >> column) {
            if (column < 0 || column >= 7) {
                std::cout << "Column must be between 0 and 6.\n";
                continue;
            }

            const std::optional<int> row = game_board->get_drop_row(column);
            if (row) return bgf::Move<char>(*row, column, player.get_symbol());
            std::cout << "That column is full. Choose another column.\n";
        } else {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a whole-number column.\n";
        }
    }
}
