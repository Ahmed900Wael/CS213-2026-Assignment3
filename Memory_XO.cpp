#include "Memory_XO.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

MemoryConsole::MemoryConsole(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> MemoryConsole::get_human_move(const Player<char> &player)
{
    int row, col;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    if (!(cin >> row >> col))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return Move<char>(col, row, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> MemoryConsole::setup_players()
{
    string s = prompt_player_name("Player X");
    PlayerType type = prompt_player_type("Player X");
    shared_ptr<Player<char>> player1 = (type == PlayerType::HUMAN)
                                           ? make_shared<Player<char>>(s, 'X', type)
                                           : make_shared<RandomPlayer<char>>(s, 'X');

    string s2 = prompt_player_name("Player O");
    PlayerType type2 = prompt_player_type("Player O");
    shared_ptr<Player<char>> player2 = (type2 == PlayerType::HUMAN)
                                           ? make_shared<Player<char>>(s2, 'O', type2)
                                           : make_shared<RandomPlayer<char>>(s2, 'O');

    return {player1, player2};
}

Memory_board::Memory_board(int rows, int columns) : Board(rows, columns)
{
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            board[r][c] = ' ';
}

bool Memory_board::update_board(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(y, x) || board[y][x] != ' ')
        return false;

    board[y][x] = move.get_symbol();
    n_moves++;
    return true;
}

vector<Move<char>> Memory_board::get_valid_moves(char symbol) const
{
    vector<Move<char>> v;
    for (size_t r = 0; r < board.size(); ++r)
        for (size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] == ' ')
                v.push_back(Move<char>(static_cast<int>(c), static_cast<int>(r), symbol));
    return v;
}

bool Memory_board::is_win(const Player<char> &player) const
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

bool Memory_board::is_draw(const Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

vector<vector<char>> Memory_board::get_display_matrix() const
{
    vector<vector<char>> v(board.size(), vector<char>(board[0].size(), ' '));
    for (size_t r = 0; r < board.size(); ++r)
        for (size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] != ' ')
                v[r][c] = '?';
    return v;
}

unique_ptr<Board<char>> Memory_board::clone() const
{
    return make_unique<Memory_board>(*this);
}