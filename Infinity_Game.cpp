#include "Infinity_Game.h"

#include <iostream>
#include <limits>
#include <utility>

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

char InfinityBoard::other_symbol(char symbol) const {
    return symbol == 'X' ? 'O' : 'X';
}

int InfinityBoard::count_marks() const {
    return static_cast<int>(mark_order.size());
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if ((symbol != 'X' && symbol != 'O') || symbol != next_symbol) return false;

    const bool expires_oldest = count_marks() >= 6;
    if (board[row][column] != BLANK) {
        if (!expires_oldest || mark_order.empty() ||
            mark_order.front().get_x() != row ||
            mark_order.front().get_y() != column) {
            return false;
        }
    }

    // On move 7 and every move after it, clear the oldest mark first. The
    // player may choose that newly freed cell as the destination this turn.
    if (expires_oldest) {
        const bgf::Move<char> oldest = mark_order.front();
        board[oldest.get_x()][oldest.get_y()] = BLANK;
        mark_order.pop_front();
    }

    board[row][column] = symbol;
    mark_order.emplace_back(row, column, symbol);
    ++n_moves;
    next_symbol = other_symbol(symbol);
    return true;
}

bool InfinityBoard::has_three(char symbol) const {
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
                const int end_row = row + 2 * direction[0];
                const int end_column = column + 2 * direction[1];
                if (!in_bounds(end_row, end_column)) continue;

                if (board[row + direction[0]][column + direction[1]] == symbol &&
                    board[end_row][end_column] == symbol) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return (player.get_symbol() == 'X' || player.get_symbol() == 'O') &&
           has_three(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    // The oldest mark keeps cycling off the board, so it cannot fill permanently.
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if ((symbol != 'X' && symbol != 'O') || symbol != next_symbol) return moves;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }

    // Once the board has six marks, the oldest cell will be freed before the
    // new mark is placed, so that cell is also a legal destination.
    if (count_marks() >= 6 && !mark_order.empty()) {
        const bgf::Move<char>& oldest = mark_order.front();
        moves.emplace_back(oldest.get_x(), oldest.get_y(), symbol);
    }
    return moves;
}

std::optional<bgf::Move<char>> InfinityBoard::get_next_expiring_move() const {
    if (count_marks() < 6 || mark_order.empty()) return std::nullopt;
    return mark_order.front();
}

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityConsoleUI::setup_players() {
    std::string x_name = prompt_player_name("Player X");
    bgf::PlayerType x_type = prompt_player_type("Player X");
    std::string o_name = prompt_player_name("Player O");
    bgf::PlayerType o_type = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> x_player;
    if (x_type == bgf::PlayerType::HUMAN) {
        x_player = std::make_shared<bgf::Player<char>>(x_name, 'X', bgf::PlayerType::HUMAN);
    } else {
        x_player = std::make_shared<bgf::RandomPlayer<char>>(x_name, 'X');
    }

    std::shared_ptr<bgf::Player<char>> o_player;
    if (o_type == bgf::PlayerType::HUMAN) {
        o_player = std::make_shared<bgf::Player<char>>(o_name, 'O', bgf::PlayerType::HUMAN);
    } else {
        o_player = std::make_shared<bgf::RandomPlayer<char>>(o_name, 'O');
    }

    return { x_player, o_player };
}

std::optional<bgf::Move<char>>
InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row = 0;
    int column = 0;

    if (const auto* board = dynamic_cast<const InfinityBoard*>(player.get_board_ptr())) {
        const auto oldest = board->get_next_expiring_move();
        if (oldest) {
            std::cout << "Oldest mark (" << oldest->get_symbol() << ") at ("
                      << oldest->get_x() << ", " << oldest->get_y()
                      << ") will expire on this move.\n";
        }
    }

    while (true) {
        std::cout << '\n' << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0 to 2): ";

        if (std::cin >> row >> column) {
            if (row >= 0 && row < 3 && column >= 0 && column < 3) {
                return bgf::Move<char>(row, column, player.get_symbol());
            }
            std::cout << "Coordinates must both be between 0 and 2.\n";
        } else {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter two whole numbers.\n";
        }
    }
}
