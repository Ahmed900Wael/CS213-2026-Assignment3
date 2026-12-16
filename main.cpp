#include "BoardGame_Framework.h"
#include "XO_Game.h"

#include "SUS_Game.h"         // #1  - Ahmed Wael (20250073)
#include "FourInARow.h"       // #2  - Ahmed Wael (20250073)
#include "FiveByFive_XO.h"    // #3  - Eyad Waleed (20250101)
#include "Word_XO.h"          // #4  - Eyad Waleed (20250101)
#include "Misere_XO.h"        // #5  - Hamad Essam (20250202)
#include "Diamond_XO.h"       // #6  - Hamad Essam (20250202)
#include "FourByFour_XO.h"    // #7  - Youssef Mohamed Osman (20250791)
#include "Pyramid_XO.h"       // #8  - Youssef Mohamed Osman (20250791)
#include "Obstacle_XO_Game.h" // #10 - Group Game 1 (All Members)
#include "Memory_XO.h"        // #12 - Group Game 2 (All Members)
#include "Ultimate_XO.h"      // #13 - Group Game 3 (All Members)

#include <iostream>
#include <limits>
#include <memory>

using namespace std;
using namespace bgf;

void play_classic_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #1 SUS (Ahmed Wael)
void play_sus()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #2 Four-in-a-row (Ahmed Wael)
void play_four_in_a_row()
{
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #3 5x5 Tic-Tac-Toe (Eyad Waleed)
void play_5x5_xo()
{
    auto ui = std::make_shared<TicTacToe5x5ConsoleUI>();
    auto board = std::make_shared<TicTacToe5x5Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #4 Word Tic-Tac-Toe (Eyad Waleed)
void play_word_xo()
{
    auto ui = std::make_shared<WordTicTacToeConsoleUI>();
    auto board = std::make_shared<WordTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #5 Misere Tic-Tac-Toe (Hamad Essam)
void play_misere_xo()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #6 Diamond Tic-Tac-Toe (Hamad Essam)
void play_diamond_xo()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #7 4x4 Moving Tic-Tac-Toe (Youssef Mohamed Osman)
void play_4x4_xo()
{
    auto ui = std::make_shared<_4x4_ConsoleUI>();
    auto board = std::make_shared<_4x4_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #8 Pyramid Tic-Tac-Toe (Youssef Mohamed Osman)
void play_pyramid_xo()
{
    auto ui = std::make_shared<pyramidConsoleUI>();
    auto board = std::make_shared<pyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ============================================================================
// Task 2: Group Games (#10, #12, #13)
// ============================================================================

// #10 Obstacles Tic-Tac-Toe (Hamad & Youssef)
void play_obstacles_xo()
{
    auto ui = std::make_shared<ObstacleXOConsoleUI>();
    auto board = std::make_shared<ObstacleXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #12 Ultimate Tic-Tac-Toe (All Members)
void play_ultimate_xo()
{
    auto ui = std::make_shared<UltimateConsoleUI>(3);
    auto players = ui->setup_players();
    auto board = std::make_shared<UltimateBoard>(9, 9, players);

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// #13 Memory Tic-Tac-Toe (Ahmed & Eyad)
void play_memory_xo()
{
    auto ui = std::make_shared<MemoryConsole>();
    auto board = std::make_shared<Memory_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void display_menu()
{
    std::cout << "\n========================================\n"
              << "       FCAI-CU Board Games Suite        \n"
              << "========================================\n"
              << "  0. Exit\n"
              << "  1. Classic X-O (3x3)\n"
              << "----------------------------------------\n"
              << "  [Individual Games]\n"
              << "  2. #1  SUS\n"
              << "  3. #2  Four-in-a-row\n"
              << "  4. #3  5x5 Tic-Tac-Toe\n"
              << "  5. #4  Word Tic-Tac-Toe\n"
              << "  6. #5  Misere Tic-Tac-Toe\n"
              << "  7. #6  Diamond Tic-Tac-Toe\n"
              << "  8. #7  4x4 Moving Tic-Tac-Toe\n"
              << "  9. #8  Pyramid Tic-Tac-Toe\n"
              << "----------------------------------------\n"
              << "  [Group Games]\n"
              << " 10. #10 Obstacles Tic-Tac-Toe\n"
              << " 11. #12 Ultimate Tic-Tac-Toe\n"
              << " 12. #13 Memory Tic-Tac-Toe\n"
              << "========================================\n"
              << "Choose a game (0-12): ";
}

int main()
{
    while (true)
    {
        display_menu();

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 0 and 12.\n";
            continue;
        }

        if (choice == 0)
        {
            std::cout << "Exiting FCAI-CU Board Games Suite. Goodbye!\n";
            break;
        }

        switch (choice)
        {
        case 1:
            play_classic_xo();
            break;
        case 2:
            play_sus();
            break;
        case 3:
            play_four_in_a_row();
            break;
        case 4:
            play_5x5_xo();
            break;
        case 5:
            play_word_xo();
            break;
        case 6:
            play_misere_xo();
            break;
        case 7:
            play_diamond_xo();
            break;
        case 8:
            play_4x4_xo();
            break;
        case 9:
            play_pyramid_xo();
            break;
        case 10:
            play_obstacles_xo();
            break;
        case 11:
            play_ultimate_xo();
            break;
        case 12:
            play_memory_xo();
            break;
        default:
            std::cout << "Invalid choice. Please select an option from 0 to 12.\n";
            break;
        }
    }
    return 0;
}