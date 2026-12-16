#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "MisereGame.h"
#include "DiamondGame.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"
#include "MyGame.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fourinrow() {
    auto ui = std::make_shared<FourInRowConsoleUI>();
    auto board = std::make_shared<FourInRowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fivebyfive() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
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

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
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
            << "2. SUS\n"
            << "3. Four-in-a-row\n"
            << "4. 5x5 Tic-Tac-Toe\n"
            << "5. Word Tic-Tac-Toe\n"
            << "6. Misere Tic-Tac-Toe\n"
            << "7. Diamond Tic-Tac-Toe\n"
            << "8. 4x4 Tic-Tac-Toe\n"
            << "9. Pyramid Tic-Tac-Toe\n"
            << "10. Numerical Tic-Tac-Toe\n"
            << "11. Infinity Tic-Tac-Toe\n"
            << "12. Memory Tic-Tac-Toe\n"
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
            play_sus();
            break;
        case 3:
            play_fourinrow();
            break;
        case 4:
            play_fivebyfive();
            break;
        case 5:
            play_word();
            break;
        case 6:
            play_misere();
            break;
        case 7:
            play_diamond();
            break;
        case 8:
            play_fourbyfour();
            break;
        case 9:
            play_pyramid();
            break;
        case 10:
            play_numerical();
            break;
        case 11:
            play_infinity();
            break;
        case 12:
            play_memory();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
