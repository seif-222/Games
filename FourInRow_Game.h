#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Connect-Four style game played by placing a mark in the lowest empty cell
// of a selected column on a 6x7 board.
class FourInRowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    char next_symbol = 'X';

    char other_symbol(char symbol) const;
    bool has_four(char symbol) const;
    bool has_any_winner() const;

public:
    FourInRowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::optional<int> get_drop_row(int column) const;
    bool is_full() const;
};

class FourInRowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInRowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
