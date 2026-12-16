#include "Memory_Game.h"

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    // diagonals
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == ' ') {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}

// the real X and O stay in board, the screen only shows #
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> hidden = board;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (hidden[r][c] != ' ') {
                hidden[r][c] = '#';
            }
        }
    }

    return hidden;
}

MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std::string p1_name = prompt_player_name("Player X");
    bgf::PlayerType p1_type = prompt_player_type("Player X");

    std::shared_ptr<bgf::Player<char>> p1;
    if (p1_type == bgf::PlayerType::HUMAN) {
        p1 = std::make_shared<bgf::Player<char>>(p1_name, 'X', bgf::PlayerType::HUMAN);
    } else {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(p1_name, 'X');
    }

    std::string p2_name = prompt_player_name("Player O");
    bgf::PlayerType p2_type = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> p2;
    if (p2_type == bgf::PlayerType::HUMAN) {
        p2 = std::make_shared<bgf::Player<char>>(p2_name, 'O', bgf::PlayerType::HUMAN);
    } else {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(p2_name, 'O');
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
