#include "DiamondGame.h"
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;


DiamondBoard :: DiamondBoard() : Board<char>(5, 5, BLANK) {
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
    char s = player.get_symbol() ;
    bool vertical1 = false;
    bool vertical2 = false;
    bool horizontal1 = false;
    bool horizontal2 = false;
    bool diagonal1_3 = false ;
    bool diagonal1_4 = false ;
    bool diagonal2_3 = false ;
    bool diagonal2_4 = false ;

    for(int i = 0 ; i < 5 ; ++i) {
        if((board[0][i] == s && board[1][i] == s && board[2][i] == s)  
        || (board[1][i] == s && board[2][i] == s && board[3][i] == s)
        || (board[2][i] == s && board[3][i] == s && board[4][i] == s)) {

            vertical1 = true ;

        }
        if ((board[0][i] == s && board[1][i] == s && board[2][i] == s && board[3][i] == s) || (board[1][i] == s && board[2][i] == s &&
           board[3][i] == s && board[4][i] == s)) {
            vertical2 = true;
        }
    }

    for(int i = 0 ; i < 5 ; ++i ) {
        if( (board[i][0] == s && board[i][1] == s && board[i][2] == s)  
        || (board[i][1] == s && board[i][2] == s && board[i][3] == s)
        || (board[i][2] == s && board[i][3] == s && board[i][4] == s)) {

            horizontal1 = true ;

        }
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s && board[i][3] == s) || (board[i][1] == s && board[i][2] == s &&
           board[i][3] == s && board[i][4] == s)) {
            horizontal2 = true;
        }
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j)
            if (board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s) diagonal1_3 = true;
        for (int j = 2; j < 5; ++j)
            if (board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s) diagonal2_3 = true;
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j)
            if (board[i][j]==s && board[i+1][j+1]==s && board[i+2][j+2]==s && board[i+3][j+3]==s) diagonal1_4 = true;
        for (int j = 3; j < 5; ++j)
            if (board[i][j]==s && board[i+1][j-1]==s && board[i+2][j-2]==s && board[i+3][j-3]==s) diagonal2_4 = true;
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
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
        



    
