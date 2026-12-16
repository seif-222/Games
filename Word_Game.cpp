#include "Word_Game.h"
#include <fstream>

WordBoard::WordBoard() : bgf::Board<char>(3, 3, ' ') {
    std::ifstream file("dic.txt");
    if (!file) {
        std::cout << "Could not open dic.txt, put it next to the program.\n";
    }

    std::string word;
    while (file >> word) {
        for (int i = 0; i < (int)word.size(); i++) {
            if (word[i] >= 'a' && word[i] <= 'z') {
                word[i] = word[i] - 'a' + 'A';
            }
        }
        dict.insert(word);
    }
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    if (a == ' ' || b == ' ' || c == ' ') {
        return false;
    }

    std::string word = "";
    word += a;
    word += b;
    word += c;

    return dict.count(word) > 0;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A';
    }

    if (letter < 'A' || letter > 'Z') {
        return false;
    }

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    // rows
    for (int r = 0; r < 3; r++) {
        if (is_valid_word(board[r][0], board[r][1], board[r][2])) {
            return true;
        }
    }

    // columns
    for (int c = 0; c < 3; c++) {
        if (is_valid_word(board[0][c], board[1][c], board[2][c])) {
            return true;
        }
    }

    // diagonals
    if (is_valid_word(board[0][0], board[1][1], board[2][2])) {
        return true;
    }
    if (is_valid_word(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    // every empty cell with every letter
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == ' ') {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    moves.push_back(bgf::Move<char>(r, c, ch));
                }
            }
        }
    }

    return moves;
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::string p1_name = prompt_player_name("Player 1");
    bgf::PlayerType p1_type = prompt_player_type("Player 1");

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_type == bgf::PlayerType::HUMAN) {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, '1', bgf::PlayerType::HUMAN);
    } else if (p1_type == bgf::PlayerType::AI) {
        p1 = std::make_shared<WordAIPlayer>(p1_name, '1');
    } else {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, '1');
    }

    std::string p2_name = prompt_player_name("Player 2");
    bgf::PlayerType p2_type = prompt_player_type("Player 2");

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_type == bgf::PlayerType::HUMAN) {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, '2', bgf::PlayerType::HUMAN);
    } else if (p2_type == bgf::PlayerType::AI) {
        p2 = std::make_shared<WordAIPlayer>(p2_name, '2');
    } else {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, '2');
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !((letter >= 'A' && letter <= 'Z') || (letter >= 'a' && letter <= 'z'))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Example: 0 1 A : ";
    }

    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A';
    }

    return bgf::Move<char>(x, y, letter);
}

// backtracking AI
bool WordBoard::undo_move(const bgf::Move<char>& move) {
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
std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// backtracking AI
WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// backtracking AI
bool WordAIPlayer::opponent_can_win_next(bgf::Board<char>& sim_board) const {
    bgf::Player<char> opponent("Opponent", '?', bgf::PlayerType::HUMAN);
    std::vector<bgf::Move<char>> opp_moves = sim_board.get_valid_moves('?');

    for (int i = 0; i < (int)opp_moves.size(); i++) {
        sim_board.update_board(opp_moves[i]);
        bool wins = sim_board.is_win(opponent);
        sim_board.undo_move(opp_moves[i]);

        if (wins) {
            return true;
        }
    }
    return false;
}

// backtracking AI
std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board = real_board->clone();

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    // 1) a move that makes a word now
    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board->update_board(moves[i]);
        bool wins = sim_board->is_win(*this);
        sim_board->undo_move(moves[i]);

        if (wins) {
            return moves[i];
        }
    }

    // 2) a move after which the opponent can't make a word
    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board->update_board(moves[i]);
        bool danger = opponent_can_win_next(*sim_board);
        sim_board->undo_move(moves[i]);

        if (!danger) {
            return moves[i];
        }
    }

    // 3) no safe move, play the first one
    return moves[0];
}
