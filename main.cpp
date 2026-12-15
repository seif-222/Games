#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "MyGame.h"
#include "Infinity_Game.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_fourbyfour() {
    auto ui = std::make_shared<FourByFourXOConsoleUI>();
    auto board = std::make_shared<FourByFourXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_pyramid() {
    auto ui = std::make_shared<PyramidXOConsoleUI>();
    auto board = std::make_shared<PyramidXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic-Tac-Toe\n"
            << "3. Infinity Tic-Tac-Toe\n"
            << "4. Infinity 4x4 Tic-Tac-Toe\n"
            << "5. Infinity Pyramid Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_numerical();
            break;
        case 3:
            play_infinity();
            break;
        case 4:
            play_fourbyfour();
            break;
        case 5:
            play_pyramid();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
