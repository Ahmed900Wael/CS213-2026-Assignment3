#include "XO_Game.h"
#include "Ultimate_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== UltimateConsoleUI ================

UltimateConsoleUI::UltimateConsoleUI(int cell_width) : ConsoleUI(cell_width) {}

std::optional<bgf::Move<char>> UltimateConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row, col;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(col, row, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateConsoleUI::setup_players()
{
    std::string s = prompt_player_name("Player X");
    bgf::PlayerType type = prompt_player_type("Player X");
    std::shared_ptr<bgf::Player<char>> player1 = (type == bgf::PlayerType::HUMAN)
                                                     ? std::make_shared<bgf::Player<char>>(s, 'X', type)
                                                     : std::make_shared<bgf::RandomPlayer<char>>(s, 'X');

    std::string s2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");
    std::shared_ptr<bgf::Player<char>> player2 = (type2 == bgf::PlayerType::HUMAN)
                                                     ? std::make_shared<bgf::Player<char>>(s2, 'O', type2)
                                                     : std::make_shared<bgf::RandomPlayer<char>>(s2, 'O');

    return {player1, player2};
}

// ==================== UltimateBoard ====================

UltimateBoard::UltimateBoard(int rows, int columns, std::array<std::shared_ptr<bgf::Player<char>>, 2> players) : Board(rows, columns), players(players)
{
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            board[r][c] = ' ';
}

bool UltimateBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(y, x) || board[y][x] != ' ')
        return false;
    std::shared_ptr<bgf::Player<char>> firstPlayer = n_moves % 2 == 0 ? players[0] : players[1];
    std::shared_ptr<bgf::Player<char>> secondPlayer = n_moves % 2 == 0 ? players[1] : players[0];
    std::string s = firstPlayer->get_name();
    bgf::PlayerType type = firstPlayer->get_type();
    std::shared_ptr<bgf::Player<char>> player1 = (type == bgf::PlayerType::HUMAN)
                                                     ? std::make_shared<bgf::Player<char>>(s, firstPlayer->get_symbol(), type)
                                                     : std::make_shared<bgf::RandomPlayer<char>>(s, firstPlayer->get_symbol());

    std::string s2 = secondPlayer->get_name();
    bgf::PlayerType type2 = secondPlayer->get_type();
    std::shared_ptr<bgf::Player<char>> player2 = (type2 == bgf::PlayerType::HUMAN)
                                                     ? std::make_shared<bgf::Player<char>>(s2, secondPlayer->get_symbol(), type2)
                                                     : std::make_shared<bgf::RandomPlayer<char>>(s2, secondPlayer->get_symbol());
    auto miniPlayers = std::array<std::shared_ptr<bgf::Player<char>>, 2>{player1, player2};
    auto miniUI = std::make_shared<MiniXOConsoleUI>(y, x);
    auto miniBoard = std::make_shared<XOBoard>();

    bgf::GameEngine<char> game(miniBoard, miniPlayers, miniUI);
    game.run();
    std::cout << "\033[1A\033[2K\r";
    std::cout << "mini board (" << miniUI->get_board_row() << ", " << miniUI->get_board_column() << ") result is: ";
    if (miniBoard->is_win(*firstPlayer))
    {
        board[y][x] = firstPlayer->get_symbol();
        std::cout << firstPlayer->get_name() << "(" << firstPlayer->get_symbol() << ")" << " Wins!";
    }
    else if (miniBoard->is_win(*secondPlayer))
    {
        board[y][x] = secondPlayer->get_symbol();
        std::cout << secondPlayer->get_name() << "(" << secondPlayer->get_symbol() << ")" << " Wins!";
    }
    else
    {
        board[y][x] = 'd';
        std::cout << "Draw!";
    }
    std::cout << "\n";

    n_moves++;
    return true;
}

std::vector<bgf::Move<char>> UltimateBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> v;
    for (size_t r = 0; r < board.size(); ++r)
        for (size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] == ' ')
                v.push_back(bgf::Move<char>(static_cast<int>(c), static_cast<int>(r), symbol));
    return v;
}

bool UltimateBoard::is_win(const bgf::Player<char> &player) const
{
    char sym = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym))
            return true;
    }

    if ((board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
        (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym))
        return true;

    return false;
}

bool UltimateBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

// ==================== MiniXOConsoleUI ===============

MiniXOConsoleUI::MiniXOConsoleUI(int row, int column)
    : bgf::ConsoleUI<char>(3), board_row(row), board_column(column) {}

std::optional<bgf::Move<char>> MiniXOConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << "mini board (" << board_row << ", " << board_column << ")";
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MiniXOConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

int MiniXOConsoleUI::get_board_row() { return board_row; };
int MiniXOConsoleUI::get_board_column() { return board_column; };