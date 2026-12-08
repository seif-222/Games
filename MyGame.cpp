#include "MyGame.h"
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

NumericalBoard :: NumericalBoard() : Board<int>(3,3,BLANK) {
}

bool NumericalBoard :: update_board(const Move<int>&move) {
    if(move.get_x() < 0 || move.get_x() >= 3) {
        return false ;
    }
    if(move.get_y() < 0 || move.get_y() >= 3) {
        return false ;
    }
    if(Board<int> :: n_moves % 2 == 0 ) {
        if(move.get_symbol() % 2 == 0 ) {
            return false ;
        }
        else {
            if( move.get_symbol() < 1 || move.get_symbol() > 9 ) {
                return false ;
            }
            else {
                for(int i = 0 ; i < 3 ; ++i) {
                    for(int j = 0 ; j < 3 ; ++j) {
                        if(board[i][j] == move.get_symbol()) {
                            return false ;
                        }
                    }
                }
                if( board[move.get_x()][move.get_y()] == 0 ) {
                board[move.get_x()][move.get_y()] = move.get_symbol();
                ++n_moves ;
                return true ;
                }
                else {
                return false ;
                }

            }
        }
    }
    if(!(Board<int> :: n_moves % 2 == 0)) {
        if(move.get_symbol() %2 == 0) {
            if( move.get_symbol() < 1 || move.get_symbol() > 9 ) {
                return false ;
            }
            else {
                for(int i = 0 ; i < 3 ; ++i) {
                    for(int j = 0 ; j < 3 ; ++j) {
                        if(board[i][j] == move.get_symbol()) {
                            return false ;
                        }
                    }
                }
                if( board[move.get_x()][move.get_y()] == 0 ) {
                board[move.get_x()][move.get_y()] = move.get_symbol();
                ++n_moves ;
                return true ;
               }
                else {
                return false ;
               }

            }
            
        }
        else {
            return false ;
        }
    }
    return false ;

}
bool NumericalBoard :: is_win(const Player<int>& player) const {
    int sum = 0 ;
    //rows
    for(int i = 0 ; i < 3 ; ++i) {
        sum = board[i][0] + board[i][1] + board[i][2] ;
        if(sum == 15) {
            if(board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 ) {
                return true ;
            }
        }    
    }
    //coloumns
    for(int i = 0 ; i < 3 ; ++i) {
        sum = board[0][i] + board[1][i] + board[2][i] ;
        if(sum == 15) {
            if( board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 ) {
                return true ;
            }
        }
    }
    //diagonal1
    if( board[0][0] + board[1][1] + board[2][2] == 15 ) {
        if(board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 ) {
            return true ;
        }
    }

    //diagonal2
    if( board[0][2] + board[1][1] + board[2][0] == 15 ) {
        if(board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 ) {
            return true ;
        }
    }
    return false ;
}

bool NumericalBoard :: is_draw(const Player<int>& player) const {
    if(n_moves == 9) {
        if(!(is_win(player))) {
            return true ;
        }
    }
    return false ;
}

vector<Move<int>> NumericalBoard :: get_valid_moves(int symbol) const {
    vector<Move<int>> moves ;
    for(int value = 1 ; value <= 9 ; ++value) {
        //player 1 odd , player 2 even
        bool my_number = false ;
        if(symbol == 1 && value % 2 == 1) {
            my_number = true ;
        }
        if(symbol == 2 && value % 2 == 0) {
            my_number = true ;
        }
        bool used = false ;
        for(int i = 0 ; i < 3 ; ++i) {
            for(int j = 0 ; j < 3 ; ++j) {
                if(board[i][j] == value) {
                    used = true ;
                }
            }
        }
        if(my_number && !used) {
            for(int i = 0 ; i < 3 ; ++i) {
                for(int j = 0 ; j < 3 ; ++j) {
                    if(board[i][j] == BLANK) {
                        moves.push_back(Move<int>(i, j, value));
                    }
                }
            }
        }
    }
    return moves ;
}

NumericalConsoleUI :: NumericalConsoleUI() : ConsoleUI<int>(3) {} 

array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<int>>(name, symbol);
        case PlayerType::AI:
            return make_shared<RandomPlayer<int>>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)
    };
}
optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int>& player) {
    int x, y, symbol ;
        cout << "\n" << player.get_name() << ","
        << " enter place '(x,y)' \n  value : '1 to 9' " << endl;
    while (!(cin >> x >> y >> symbol) || x < 0 || x > 2 || y < 0 || y > 2 || symbol < 1 || symbol > 9) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers for row , coloumn from '0-2' and the value from '1-9' ";
    }

    return Move<int>(x, y, symbol);
}