#include "FiveByFive_Game.h"

int count_three(const bgf::Board<char>& b, char symbol) {
    int count = 0;

    // horizontal
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c <= 2; c++) {
            if (b.get_cell(r, c) == symbol && b.get_cell(r, c + 1) == symbol && b.get_cell(r, c + 2) == symbol) {
                count++;
            }
        }
    }

    // vertical
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c < 5; c++) {
            if (b.get_cell(r, c) == symbol && b.get_cell(r + 1, c) == symbol && b.get_cell(r + 2, c) == symbol) {
                count++;
            }
        }
    }

    // diagonal down-right
    for (int r = 0; r <= 2; r++) {
        for (int c = 0; c <= 2; c++) {
            if (b.get_cell(r, c) == symbol && b.get_cell(r + 1, c + 1) == symbol && b.get_cell(r + 2, c + 2) == symbol) {
                count++;
            }
        }
    }

    // diagonal down-left
    for (int r = 0; r <= 2; r++) {
        for (int c = 2; c < 5; c++) {
            if (b.get_cell(r, c) == symbol && b.get_cell(r + 1, c - 1) == symbol && b.get_cell(r + 2, c - 2) == symbol) {
                count++;
            }
        }
    }

    return count;
}

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, ' ') {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    // the game ends after 24 moves (one cell stays empty)
    if (n_moves >= 24) {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char my_sym = player.get_symbol();
    char opp_sym = 'X';
    if (my_sym == 'X') {
        opp_sym = 'O';
    }

    return count_three(*this, my_sym) > count_three(*this, opp_sym);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char my_sym = player.get_symbol();
    char opp_sym = 'X';
    if (my_sym == 'X') {
        opp_sym = 'O';
    }

    return count_three(*this, my_sym) < count_three(*this, opp_sym);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char my_sym = player.get_symbol();
    char opp_sym = 'X';
    if (my_sym == 'X') {
        opp_sym = 'O';
    }

    return count_three(*this, my_sym) == count_three(*this, opp_sym);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (n_moves >= 24) {
        return moves;
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == ' ') {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::string p1_name = prompt_player_name("Player X");
    bgf::PlayerType p1_type = prompt_player_type("Player X");

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_type == bgf::PlayerType::HUMAN) {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, 'X', bgf::PlayerType::HUMAN);
    } else if (p1_type == bgf::PlayerType::AI) {
        p1 = std::make_shared<FiveByFiveAIPlayer>(p1_name, 'X');
    } else {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'X');
    }

    std::string p2_name = prompt_player_name("Player O");
    bgf::PlayerType p2_type = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_type == bgf::PlayerType::HUMAN) {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, 'O', bgf::PlayerType::HUMAN);
    } else if (p2_type == bgf::PlayerType::AI) {
        p2 = std::make_shared<FiveByFiveAIPlayer>(p2_name, 'O');
    } else {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'O');
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// backtracking AI
bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

// backtracking AI
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

// backtracking AI
FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// backtracking AI
char FiveByFiveAIPlayer::opponent_symbol() const {
    if (symbol == 'X') {
        return 'O';
    }
    return 'X';
}

// backtracking AI: tries every move, goes 2 moves deep, then undoes it
int FiveByFiveAIPlayer::backtrack(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    if (depth == 2 || sim_board.get_n_moves() >= 24) {
        return count_three(sim_board, symbol) - count_three(sim_board, opponent_symbol());
    }

    if (is_my_turn) {
        int best = -10000;
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(symbol);
        for (int i = 0; i < (int)moves.size(); i++) {
            sim_board.update_board(moves[i]);
            int score = backtrack(sim_board, depth + 1, false);
            sim_board.undo_move(moves[i]);
            if (score > best) {
                best = score;
            }
        }
        return best;
    } else {
        int best = 10000;
        std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(opponent_symbol());
        for (int i = 0; i < (int)moves.size(); i++) {
            sim_board.update_board(moves[i]);
            int score = backtrack(sim_board, depth + 1, true);
            sim_board.undo_move(moves[i]);
            if (score < best) {
                best = score;
            }
        }
        return best;
    }
}

// backtracking AI
std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board = real_board->clone();

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = -10000;
    bgf::Move<char> best_move = moves[0];

    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board->update_board(moves[i]);
        int score = backtrack(*sim_board, 1, false);
        sim_board->undo_move(moves[i]);

        if (score > best_score) {
            best_score = score;
            best_move = moves[i];
        }
    }

    return best_move;
}
