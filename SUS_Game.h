#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Game-specific board and rules for SUS.
// Player 0 uses 'S' and player 1 uses 'U'; the S player moves first.
class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::array<int, 2> scores{ 0, 0 };
    char next_symbol = 'S';
    std::vector<bgf::Move<char>> move_history;
    std::vector<int> points_from_move;

    int score_index(char symbol) const;
    char other_symbol(char symbol) const;
    int count_new_sus_at(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
    bool is_full() const;
};

// Console input and player creation for a human-vs-human SUS game.
class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    const SUSBoard* board_view = nullptr; // Non-owning; set from the active player's board.

public:
    SUSConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player) override;
};
