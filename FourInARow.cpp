#include "FourInARow.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

FourInARowBoard::FourInARowBoard(int rows, int columns) : Board(rows, columns)
{
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            board[r][c] = ' ';
}

bool FourInARowBoard::update_board(const Move<char> &move)
{
    int col = move.get_x();
    if (col < 0 || col >= columns)
        return false;

    for (int r = rows - 1; r >= 0; --r)
    {
        if (board[r][col] == ' ')
        {
            board[r][col] = move.get_symbol();
            n_moves++;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::undo_move(const Move<char> &move)
{
    int col = move.get_x();
    if (col < 0 || col >= columns)
        return false;

    for (int r = 0; r < rows; ++r)
    {
        if (board[r][col] != ' ')
        {
            board[r][col] = ' ';
            n_moves--;
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::has_four_in_a_row(char sym) const
{
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;

    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;

    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                return true;

    for (int r = 3; r < rows; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == sym && board[r - 1][c + 1] == sym &&
                board[r - 2][c + 2] == sym && board[r - 3][c + 3] == sym)
                return true;

    return false;
}

bool FourInARowBoard::is_win(const Player<char> &player) const
{
    return has_four_in_a_row(player.get_symbol());
}

bool FourInARowBoard::is_draw(const Player<char> &player) const
{
    return (n_moves == rows * columns) && !is_win(player);
}

vector<Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int c = 0; c < columns; ++c)
    {
        if (board[0][c] == ' ') // Column still has at least one open slot
        {
            moves.emplace_back(c, 0, symbol);
        }
    }
    return moves;
}

unique_ptr<Board<char>> FourInARowBoard::clone() const
{
    return make_unique<FourInARowBoard>(*this);
}

FourInARowConsoleUI::FourInARowConsoleUI(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> FourInARowConsoleUI::get_human_move(const Player<char> &player)
{
    int col = -1;
    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter column (0-6): ";

    if (!(cin >> col))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(col, 0, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> FourInARowConsoleUI::setup_players()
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