#ifndef DIAMONDGAME_H
#define DIAMONDGAME_H
#include "BoardGame_Framework.h"

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class DiamondAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int count_lines(const bgf::Board<char>& b, char s) const;
    int backtrack(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const;

public:
    DiamondAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};



#endif