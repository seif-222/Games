#include "SUS_Game.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::score_index(char symbol) const {
    if (symbol == 'S') return 0;
    if (symbol == 'U') return 1;
    return -1;
}

char SUSBoard::other_symbol(char symbol) const {
    return symbol == 'S' ? 'U' : 'S';
}

int SUSBoard::count_new_sus_at(int x, int y) const {
    // Only count lines containing the last move, so previously scored lines
    // are not counted again on later turns.
    constexpr int directions[4][2] = {
        { 0, 1 },   // horizontal
        { 1, 0 },   // vertical
        { 1, 1 },   // diagonal down-right
        { 1, -1 }   // diagonal down-left
    };

    int completed = 0;
    for (const auto& direction : directions) {
        const int dx = direction[0];
        const int dy = direction[1];

        // The newly placed cell can occupy any of the three positions.
        for (int offset = 0; offset < 3; ++offset) {
            const int start_x = x - offset * dx;
            const int start_y = y - offset * dy;
            const int end_x = start_x + 2 * dx;
            const int end_y = start_y + 2 * dy;

            if (!in_bounds(start_x, start_y) || !in_bounds(end_x, end_y)) {
                continue;
            }

            if (board[start_x][start_y] == 'S' &&
                board[start_x + dx][start_y + dy] == 'U' &&
                board[end_x][end_y] == 'S') {
                ++completed;
            }
        }
    }
    return completed;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (score_index(symbol) < 0 || symbol != next_symbol) return false;

    board[x][y] = symbol;
    const int gained = count_new_sus_at(x, y);
    scores[score_index(symbol)] += gained;
    move_history.push_back(move);
    points_from_move.push_back(gained);
    ++n_moves;
    next_symbol = other_symbol(symbol);
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    if (move_history.empty()) return false;

    // Copy before popping the vector; keeping a reference here would dangle.
    const bgf::Move<char> last = move_history.back();
    if (last.get_x() != move.get_x() ||
        last.get_y() != move.get_y() ||
        last.get_symbol() != move.get_symbol()) {
        return false;
    }

    const int index = score_index(last.get_symbol());
    if (index < 0 || !in_bounds(last.get_x(), last.get_y()) ||
        board[last.get_x()][last.get_y()] != last.get_symbol()) {
        return false;
    }

    scores[index] -= points_from_move.back();
    board[last.get_x()][last.get_y()] = BLANK;
    move_history.pop_back();
    points_from_move.pop_back();
    --n_moves;
    next_symbol = last.get_symbol();
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    const int index = score_index(player.get_symbol());
    return index >= 0 && scores[index] > scores[1 - index];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    const int index = score_index(player.get_symbol());
    return index >= 0 && scores[index] < scores[1 - index];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player; // The result is a tie between both players, not a single player.
    return is_full() && scores[0] == scores[1];
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != next_symbol || score_index(symbol) < 0) return moves;

    moves.reserve(std::max(0, rows * columns - n_moves));
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] == BLANK) {
                moves.emplace_back(x, y, symbol);
            }
        }
    }
    return moves;
}

int SUSBoard::get_score(char symbol) const {
    const int index = score_index(symbol);
    return index < 0 ? 0 : scores[index];
}

bool SUSBoard::is_full() const {
    return n_moves >= rows * columns;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void SUSConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    if (board_view) {
        std::cout << "Score - S: " << board_view->get_score('S')
                  << " | U: " << board_view->get_score('U') << "\n";
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
    std::string s_name = prompt_player_name("Player S");
    std::string u_name = prompt_player_name("Player U");

    return {
        std::make_shared<bgf::Player<char>>(
            std::move(s_name), 'S', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(
            std::move(u_name), 'U', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row = 0;
    int column = 0;

    // The engine attaches its board to each player. Keep a read-only view so
    // the console UI can show the running score without putting I/O in SUSBoard.
    board_view = dynamic_cast<const SUSBoard*>(player.get_board_ptr());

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
