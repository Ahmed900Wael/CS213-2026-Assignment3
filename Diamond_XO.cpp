#include "Diamond_XO.h"
#include <cmath>
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

DiamondBoard::DiamondBoard(int rows, int columns) : Board(rows, columns)
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            board[r][c] = is_valid_diamond_cell(r, c) ? ' ' : '#';
        }
    }
}

bool DiamondBoard::is_valid_diamond_cell(int r, int c) const
{
    return (r >= 0 && r < rows && c >= 0 && c < columns &&
            (std::abs(r - 2) + std::abs(c - 2) <= 2));
}

bool DiamondBoard::update_board(const Move<char> &move)
{
    int x = move.get_x(); // column
    int y = move.get_y(); // row

    if (!is_valid_diamond_cell(y, x) || board[y][x] != ' ')
        return false;

    board[y][x] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_diamond_cell(y, x) || board[y][x] == ' ' || board[y][x] == '#')
        return false;

    board[y][x] = ' ';
    n_moves--;
    return true;
}

bool DiamondBoard::has_three_in_a_row(char symbol) const
{
    // Rows
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c <= columns - 3; ++c)
        {
            if (is_valid_diamond_cell(r, c) && is_valid_diamond_cell(r, c + 1) && is_valid_diamond_cell(r, c + 2) &&
                board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol)
            {
                return true;
            }
        }
    }

    // Columns
    for (int c = 0; c < columns; ++c)
    {
        for (int r = 0; r <= rows - 3; ++r)
        {
            if (is_valid_diamond_cell(r, c) && is_valid_diamond_cell(r + 1, c) && is_valid_diamond_cell(r + 2, c) &&
                board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol)
            {
                return true;
            }
        }
    }

    // Diagonals
    for (int r = 0; r <= rows - 3; ++r)
    {
        for (int c = 0; c <= columns - 3; ++c)
        {
            if (is_valid_diamond_cell(r, c) && is_valid_diamond_cell(r + 1, c + 1) && is_valid_diamond_cell(r + 2, c + 2) &&
                board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol)
            {
                return true;
            }

            if (is_valid_diamond_cell(r, c + 2) && is_valid_diamond_cell(r + 1, c + 1) && is_valid_diamond_cell(r + 2, c) &&
                board[r][c + 2] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c] == symbol)
            {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_win(const Player<char> &player) const
{
    return has_three_in_a_row(player.get_symbol());
}

bool DiamondBoard::is_draw(const Player<char> &player) const
{
    // Only 13 of the 25 squares in the 5x5 matrix are inside the diamond
    return (n_moves == 13) && !is_win(player);
}

vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (is_valid_diamond_cell(r, c) && board[r][c] == ' ')
            {
                moves.emplace_back(c, r, symbol); // x = c, y = r
            }
        }
    }
    return moves;
}

unique_ptr<Board<char>> DiamondBoard::clone() const
{
    return make_unique<DiamondBoard>(*this);
}

DiamondConsoleUI::DiamondConsoleUI(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char> &player)
{
    int r = -1;
    int c = -1;
    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and col (0-4, '#' cells are blocked): ";

    if (!(cin >> r >> c))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(c, r, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    string nameX = prompt_player_name("Player X");
    PlayerType typeX = prompt_player_type("Player X");
    auto p1 = (typeX == PlayerType::HUMAN)
                  ? make_shared<Player<char>>(nameX, 'X', typeX)
                  : make_shared<RandomPlayer<char>>(nameX, 'X');

    string nameO = prompt_player_name("Player O");
    PlayerType typeO = prompt_player_type("Player O");
    auto p2 = (typeO == PlayerType::HUMAN)
                  ? make_shared<Player<char>>(nameO, 'O', typeO)
                  : make_shared<RandomPlayer<char>>(nameO, 'O');

    return {p1, p2};
}