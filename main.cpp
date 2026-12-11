#include "BoardGame_Framework.h"

#include <iostream>

#include "4x4_Tic-Tac-Toe.h"
#include "Obstacle_XO_Game.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "XO_Game.h"
void play_xo() {
    auto ui = std::make_shared<_4x4_ConsoleUI>();
    auto board = std::make_shared<_4x4_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void playxo() {
    auto ui = std::make_shared<pyramidConsoleUI>();
    auto board = std::make_shared<pyramidBoard>();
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
                playxo();
                break;
            case 3:
                xo();
                break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}