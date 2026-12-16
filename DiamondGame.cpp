#include "DiamondGame.h"
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;
DiamondBoard::DiamondBoard() : Board<char>(7, 7, BLANK) {

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {

            if ((i == 0 || i == 6) && j != 3)
                board[i][j] = '#';

            else if ((i == 1 || i == 5) && (j < 2 || j > 4))
                board[i][j] = '#';

            else if ((i == 2 || i == 4) && (j < 1 || j > 5))
                board[i][j] = '#';
        }
    }
}

bool DiamondBoard :: update_board(const Move<char>& move) {
    int x = move.get_x() ;
    int y = move.get_y() ;
    char sym = move.get_symbol() ;
    if(!in_bounds(x,y) || board[x][y] != BLANK) {
        return false ;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard :: is_win(const Player<char>& player) const {
    char s = player.get_symbol();
    bool vertical1 = false;
    bool vertical2 = false;
    bool horizontal1 = false;
    bool horizontal2 = false;
    bool diagonal1_3 = false;
    bool diagonal1_4 = false;
    bool diagonal2_3 = false;
    bool diagonal2_4 = false;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (board[i][j] == s && board[i+1][j] == s && board[i+2][j] == s)
                vertical1 = true;
        }
    }

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (board[i][j] == s && board[i+1][j] == s &&
                board[i+2][j] == s && board[i+3][j] == s)
                vertical2 = true;
        }
    }

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s)
                horizontal1 = true;
        }
    }

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == s && board[i][j+1] == s &&
                board[i][j+2] == s && board[i][j+3] == s)
                horizontal2 = true;
        }
    }

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == s && board[i+1][j+1] == s &&
                board[i+2][j+2] == s)
                diagonal1_3 = true;
        }

        for (int j = 2; j < 7; ++j) {
            if (board[i][j] == s && board[i+1][j-1] == s &&
                board[i+2][j-2] == s)
                diagonal2_3 = true;
        }
    }

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == s && board[i+1][j+1] == s &&
                board[i+2][j+2] == s && board[i+3][j+3] == s)
                diagonal1_4 = true;
        }

        for (int j = 3; j < 7; ++j) {
            if (board[i][j] == s && board[i+1][j-1] == s &&
                board[i+2][j-2] == s && board[i+3][j-3] == s)
                diagonal2_4 = true;
        }
    }

    return (vertical2 && (horizontal1 || diagonal1_3 || diagonal2_3)) ||
           (horizontal2 && (vertical1 || diagonal1_3 || diagonal2_3)) ||
           (diagonal1_4 && (vertical1 || horizontal1 || diagonal2_3)) ||
           (diagonal2_4 && (vertical1 || horizontal1 || diagonal1_3));
}
bool DiamondBoard :: is_draw(const Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}
std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI:: setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondAIPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 || (player.get_board_ptr()->get_cell(x, y) == '#')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

bool DiamondBoard :: undo_move(const Move<char>& move) {
    int x = move.get_x() ;
    int y = move.get_y() ;
    if(!in_bounds(x,y) || board[x][y] == BLANK) {
        return false ;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

DiamondAIPlayer::DiamondAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char DiamondAIPlayer::opponent_symbol() const {
    if (symbol == 'X') {
        return 'O';
    }
    return 'X';
}

int DiamondAIPlayer::count_lines(const bgf::Board<char>& b, char s) const {
    int count = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            // horizontal
            if (j + 2 < 5 && b.get_cell(i, j) == s && b.get_cell(i, j + 1) == s && b.get_cell(i, j + 2) == s) {
                count++;
            }
            // vertical
            if (i + 2 < 5 && b.get_cell(i, j) == s && b.get_cell(i + 1, j) == s && b.get_cell(i + 2, j) == s) {
                count++;
            }
            // diagonal down-right
            if (i + 2 < 5 && j + 2 < 5 && b.get_cell(i, j) == s && b.get_cell(i + 1, j + 1) == s && b.get_cell(i + 2, j + 2) == s) {
                count++;
            }
            // diagonal down-left
            if (i + 2 < 5 && j - 2 >= 0 && b.get_cell(i, j) == s && b.get_cell(i + 1, j - 1) == s && b.get_cell(i + 2, j - 2) == s) {
                count++;
            }
        }
    }
    return count;
}

int DiamondAIPlayer::backtrack(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    bgf::Player<char> me("me", symbol, bgf::PlayerType::HUMAN);
    bgf::Player<char> opponent("opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) {
        return 1000 - depth;
    }
    if (sim_board.is_win(opponent)) {
        return -1000 + depth;
    }
    if (depth == 2 || sim_board.get_n_moves() == 25) {
        return count_lines(sim_board, symbol) - count_lines(sim_board, opponent_symbol());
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

std::optional<bgf::Move<char>> DiamondAIPlayer::choose_move() {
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

        



    
