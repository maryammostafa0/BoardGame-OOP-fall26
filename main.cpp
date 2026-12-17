#include "BoardGame_Framework.h"
#include "Memory_Tic-Tac-Toe.h"
#include "Infinity_Tic-Tac-Toe.h"
#include "Misere_Tic-Tac-Toe.h"
#include "Diamond_tic-tac-toe.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "Numerical_Tic-Tac-Toe.h"
#include "XO_5x5_Game.h"
#include "Word_Game.h"
#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

void play_FourInRow() {
    auto ui = std::make_shared<FourInRowConsoleUI>();
    auto board = std::make_shared<FourInRowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memoryxo() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<Infinity_UI>();
    auto board = std::make_shared<Infinity_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<Misere_UI>();
    auto board = std::make_shared<Misere_Board>();
    auto players = ui->setup_players();
    auto game = std::make_shared<bgf::GameEngine<char>>(board, players, ui);
    game->run();
}

void play_diamond() {
    auto ui = std::make_shared<Diamond_UI>();
    auto board = std::make_shared<Diamond_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<Numerical_UI>();
    auto board = std::make_shared<Numerical_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_5x5_xo() {
    auto ui = std::make_shared<XO_5x5_ConsoleUI>();
    auto board = std::make_shared<XO_5x5_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<Word_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Memory X-O (3x3)\n"
            << "2. Infinity Tic-Tac-Toe\n"
            << "3. 5x5 Tic-Tac-Toe\n"
            << "4. Word Game\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "6. Diamond Tic-Tac-Toe\n"
            << "7. SUS\n"
            << "8. Pyramid Game\n"
            << "9. Four in a Row\n"
            << "10. Numerical Tic-Tac-Toe\n"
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
            play_memoryxo();
            break;
        case 2:
            play_infinity();
            break;
        case 3:
            play_5x5_xo();
            break;
        case 4:
            play_word();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            play_SUS();   
            break;
        case 8:
            play_pyramid();
            break;
        case 9:
            play_FourInRow();   
            break;
        case 10:
            play_numerical();   
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}