#include "SUS_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

SUSBoard::SUSBoard(int rows, int columns) : Board(rows, columns)
{
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            board[r][c] = ' ';
}

int SUSBoard::count_sus_sequences() const
{
    int count = 0;

    // Check 3 rows
    for (int r = 0; r < 3; ++r)
    {
        if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S')
            count++;
    }

    // Check 3 columns
    for (int c = 0; c < 3; ++c)
    {
        if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S')
            count++;
    }

    // Check 2 diagonals
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
        count++;

    return count;
}

bool SUSBoard::update_board(const Move<char> &move)
{
    int x = move.get_x(); // column
    int y = move.get_y(); // row
    char sym = move.get_symbol();

    if (!in_bounds(y, x) || board[y][x] != ' ' || (sym != 'S' && sym != 'U'))
        return false;

    int prev_total = count_sus_sequences();
    board[y][x] = sym;
    n_moves++;
    int new_total = count_sus_sequences();

    int gained = new_total - prev_total;
    if (gained > 0)
    {
        if (sym == 'S')
            score_S += gained;
        else
            score_U += gained;

        cout << "  -> Player " << sym << " formed " << gained
             << " SUS sequence(s)! [Score — S: " << score_S
             << " | U: " << score_U << "]\n";
    }

    return true;
}

bool SUSBoard::undo_move(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(y, x) || board[y][x] == ' ')
        return false;

    int prev_total = count_sus_sequences();
    board[y][x] = ' ';
    n_moves--;
    int new_total = count_sus_sequences();

    int lost = prev_total - new_total;
    if (lost > 0)
    {
        if (sym == 'S')
            score_S -= lost;
        else
            score_U -= lost;
    }

    return true;
}

bool SUSBoard::is_win(const Player<char> &player) const
{
    if (n_moves < 9)
        return false;

    char sym = player.get_symbol();
    return (sym == 'S') ? (score_S > score_U) : (score_U > score_S);
}

bool SUSBoard::is_lose(const Player<char> &player) const
{
    if (n_moves < 9)
        return false;

    char sym = player.get_symbol();
    return (sym == 'S') ? (score_S < score_U) : (score_U < score_S);
}

bool SUSBoard::is_draw(const Player<char> &player) const
{
    return (n_moves == 9) && (score_S == score_U);
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == ' ')
                moves.emplace_back(c, r, symbol);
    return moves;
}

unique_ptr<Board<char>> SUSBoard::clone() const
{
    return make_unique<SUSBoard>(*this);
}

SUSConsoleUI::SUSConsoleUI(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char> &player)
{
    int r = -1, c = -1;
    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and col (0-2): ";

    if (!(cin >> r >> c))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(c, r, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players()
{
    string nameS = prompt_player_name("Player S");
    PlayerType typeS = prompt_player_type("Player S");
    auto p1 = (typeS == PlayerType::HUMAN)
                  ? make_shared<Player<char>>(nameS, 'S', typeS)
                  : make_shared<RandomPlayer<char>>(nameS, 'S');

    string nameU = prompt_player_name("Player U");
    PlayerType typeU = prompt_player_type("Player U");
    auto p2 = (typeU == PlayerType::HUMAN)
                  ? make_shared<Player<char>>(nameU, 'U', typeU)
                  : make_shared<RandomPlayer<char>>(nameU, 'U');

    return {p1, p2};
}