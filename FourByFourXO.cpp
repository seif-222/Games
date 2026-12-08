#include "FourByFourXO.h"
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <limits>

FourByFourXOBoard::FourByFourXOBoard() 
    : bgf::Board<char>(4,4, BLANK){
        const char top[4] = {'O', 'X', 'O', 'X'};
        const char bottom[4] = {'X', 'O', 'X', 'O'};
        for (int i = 0; i < 4; i++){
            board[0][i] = top[i];
            board[3][i] = bottom[i];
        }
        
}

bool FourByFourXOBoard::update_board(const bgf::Move<char>& move) {
    int fx = *move.get_from_x(), fy = *move.get_from_y(); // where it comes from
    int tx = move.get_x(), ty = move.get_y(); // where it goes to
    char s = move.get_symbol();
    if(!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false; // is position that token leaves/move to is in bounds
    if(board[fx][fy] != s) return false; // is that my token or not
    if(board[tx][ty] != BLANK) return false; // is the position token will move to is empty or not
    if(std::abs(fx - tx) + std::abs(fy - ty) != 1) return false; //it needs only one change wether in x or y without diagonal moves
    board[fx][fy] = BLANK;
    board[tx][ty] = s;
    ++n_moves;
    return true;
}

bool FourByFourXOBoard::undo_move(const bgf::Move<char>& move){
    int tx = move.get_x(), ty = move.get_y();
    int fx = *move.get_from_x(), fy = *move.get_from_y();
    char s = move.get_symbol();
    if(!in_bounds(fx, fy) || !in_bounds(tx, ty) ) return false;
    if (board[tx][ty] != s || board[fx][fy] != BLANK) return false; // was it correct move or not
    board[tx][ty] = BLANK; // take symbol off the new cell
    board[fx][fy] = s; // return the symbol to the old one
    --n_moves;
    return true;
}

bool FourByFourXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 4; i++){
        if((board[i][0] == s && board[i][1] == s && board[i][2] == s) || (board[i][1] == s && board[i][2] == s && board[i][3] == s) ||(board[0][i] == s && board[1][i] == s && board[2][i] == s) || (board[1][i] == s && board[2][i] == s && board[3][i] == s)){
            return true;
        }
    }
    return ( 
        (board[0][0] == s && board[1][1] == s && board[2][2] == s) 
        || 
        (board[1][1] == s && board[2][2] == s && board[3][3] == s)
        ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s)
        ||
        (board[0][1] == s && board[1][2] == s && board[2][3] == s)
        ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s)
        ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s)
        ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s)
        
    ) ;
    
}

bool FourByFourXOBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves > 60 && !is_win(player)); // token can be slided forever without making anyone win so it should be limited with number of moves
}

std::unique_ptr<bgf::Board<char>> FourByFourXOBoard::clone() const {
    return std::make_unique<FourByFourXOBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = { -1, 1, 0, 0 };   // up, down, left, right
    const int dy[4] = { 0, 0, -1, 1 };   // up, down, left, right

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != symbol) continue; // only my tokens
            for (int d = 0; d < 4; d++) {
                int nx = i + dx[d], ny = j + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK)
                    moves.emplace_back(nx, ny, symbol, i, j);  // to (nx,ny), from (i,j)
            }
        }
    }
    return moves;
}

FourByFourXOMinimaxPlayer::FourByFourXOMinimaxPlayer(std::string name, char symbol)
: bgf::Player<char>(std::move(name) ,symbol , bgf::PlayerType::AI){
}
char FourByFourXOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int FourByFourXOMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth; // if AI wins, return big positive score
    if (sim_board.is_win(opp_probe))  return depth - 1000; // if opponent wins, return big negative score
    if (sim_board.is_draw(self_probe)) return 0; // return 0 if draw
    if (depth >= 4) return 0; // looked far enough and stops the search at 4


    if (is_maximizing){
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false)); // increment steps in imagination game by 1 and return is_max as false to make opponent replies
            sim_board.undo_move(move);
        }
        return best_score;
    }else{
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true)); // increment steps in imagination game by 1 and return is_max as true to make AI replies
            sim_board.undo_move(move);
        }
        return best_score;

    }
}

std::optional<bgf::Move <char>> FourByFourXOMinimaxPlayer::choose_move(){
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


FourByFourXOConsoleUI::FourByFourXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourXOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourByFourXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_row from_col to_row to_col (0 to 3): ";
        
    while (!(std::cin >> fx >> fy >> tx >> ty) || fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
           tx < 0 || tx > 3 || ty < 0 || ty > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}