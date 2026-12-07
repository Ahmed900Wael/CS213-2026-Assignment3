#include "Obstacle_XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

// ==================== ObstacleXOBoard ====================

ObstacleXOBoard::ObstacleXOBoard()
    : bgf::Board<char>(6, 6, BLANK)
{
    static bool seeded = false;
    if (!seeded)
    {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        seeded = true;
    }
}

void ObstacleXOBoard::add_random_obstacles(int count)
{
    int placed = 0;
    while (placed < count)
    {
        int x = std::rand() % 6;
        int y = std::rand() % 6;
        if (board[x][y] == BLANK)
        {
            board[x][y] = '#';
            placed++;
        }
    }
}

bool ObstacleXOBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    if (n_moves % 2 == 0)
        add_random_obstacles(2);

    return true;
}

bool ObstacleXOBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if ((board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s))
            {
                return true;
            }
        }
    }
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s))
            {
                return true;
            }
        }
    }
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if ((board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s))
            {
                return true;
            }
        }
    }
    for (int i = 5; i > 1; i--)
    {
        for (int j = 0; j < 4; j++)
        {
            if ((board[i - 2][j + 2] == s && board[i - 1][j + 1] == s && board[i][j] == s))
            {
                return true;
            }
        }
    }
    return false;
}

bool ObstacleXOBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves >= 18 && !is_win(player);
}

std::vector<bgf::Move<char>> ObstacleXOBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(18 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ==================== ObstacleXOConsoleUI ====================

ObstacleXOConsoleUI::ObstacleXOConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstacleXOConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> ObstacleXOConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
