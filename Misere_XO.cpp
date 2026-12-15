#include "Misere_XO.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

MisereBoard::MisereBoard(int rows, int columns) : Board(rows, columns)
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            board[r][c] = ' ';
        }
    }
}

bool MisereBoard::update_board(const Move<char> &move)
{
    int x = move.get_x(); // column
    int y = move.get_y(); // row

    if (!in_bounds(y, x) || board[y][x] != ' ')
        return false;

    board[y][x] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::undo_move(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(y, x) || board[y][x] == ' ')
        return false;

    board[y][x] = ' ';
    n_moves--;
    return true;
}

bool MisereBoard::has_three_in_a_row(char sym) const
{
    // Rows & Columns
    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym))
        {
            return true;
        }
    }

    // Diagonals
    if ((board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
        (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym))
    {
        return true;
    }

    return false;
}

bool MisereBoard::is_win(const Player<char> &player) const
{
    // Rule: Getting 3 in a row LOSES; you WIN when your opponent gets 3 in a row
    char opponent_sym = (player.get_symbol() == 'X') ? 'O' : 'X';
    return has_three_in_a_row(opponent_sym);
}

bool MisereBoard::is_lose(const Player<char> &player) const
{
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char> &player) const
{
    return (n_moves == 9) && !is_win(player) && !is_lose(player);
}

vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == ' ')
            {
                moves.emplace_back(c, r, symbol); // x = c, y = r
            }
        }
    }
    return moves;
}

unique_ptr<Board<char>> MisereBoard::clone() const
{
    return make_unique<MisereBoard>(*this);
}

MisereConsoleUI::MisereConsoleUI(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char> &player)
{
    int r = -1;
    int c = -1;
    cout << player.get_name() << " (" << player.get_symbol()
         << ") [Avoid 3-in-a-row!], enter row and col (0-2): ";

    if (!(cin >> r >> c))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(c, r, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players()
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