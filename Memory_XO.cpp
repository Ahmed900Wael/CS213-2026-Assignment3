#include "Memory_XO.h"
#include <array>
using namespace std;
using namespace bgf;
int main()
{
  shared_ptr<Memory_board> board_ptr = make_shared<Memory_board>(3, 3);
  shared_ptr<MemoryConsole> console_ptr = make_shared<MemoryConsole>(3);
  array<shared_ptr<Player<char>>, 2> player_ptr_array = console_ptr->setup_players();
  GameEngine<char> ge(board_ptr, player_ptr_array, console_ptr);
  ge.run();
  return 0;
}

MemoryConsole::MemoryConsole(int cell_width) : ConsoleUI(cell_width) {}

optional<Move<char>> MemoryConsole::get_human_move(const Player<char> &player)
{
  int row, col;
  cout << "choose a move in r c notation: ";
  cin >> row >> col;
  return Move<char>(col, row, player.get_symbol());
}

array<shared_ptr<Player<char>>, 2> MemoryConsole::setup_players()
{
  string s = prompt_player_name("player X");
  PlayerType type = prompt_player_type("player X");
  shared_ptr<Player<char>> player1;
  if (type == PlayerType::HUMAN)
  {
    player1 = make_shared<Player<char>>(s, 'X', type);
  }
  else
  {
    player1 = make_shared<RandomPlayer<char>>(s, 'X');
  }
  string s2 = prompt_player_name("player O");
  PlayerType type2 = prompt_player_type("player O");
  shared_ptr<Player<char>> player2;
  if (type2 == PlayerType::HUMAN)
  {
    player2 = make_shared<Player<char>>(s2, 'O', type2);
  }
  else
  {
    player2 = make_shared<RandomPlayer<char>>(s2, 'O');
  }
  return array<shared_ptr<Player<char>>, 2>{player1, player2};
}

Memory_board::Memory_board(int rows, int columns) : Board(rows, columns) {}
bool Memory_board::update_board(const Move<char> &move)
{
  int x = move.get_x();
  int y = move.get_y();
  if (!in_bounds(y, x) || board[y][x] != '\0')
  {
    return false;
  }
  board[y][x] = move.get_symbol();
  n_moves++;
  return true;
}

vector<Move<char>> Memory_board::get_valid_moves(char symbol) const
{
  vector<Move<char>> v;
  for (int r = 0; r < board.size(); r++)
  {
    for (int c = 0; c < board[r].size(); c++)
    {
      if (board[r][c] == '\0')
        v.push_back(Move<char>(c, r, symbol));
    }
  }
  return v;
}

bool Memory_board::is_draw(const Player<char> &player) const
{
  return n_moves == 9 && !is_win(player);
}

bool Memory_board::is_win(const Player<char> &player) const
{
  char sym = player.get_symbol();

  for (int i = 0; i < 3; ++i)
  {
    if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
        (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym))
    {
      return true;
    }
  }

  if ((board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) ||
      (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym))
  {
    return true;
  }

  return false;
}

std::vector<std::vector<char>> Memory_board::get_display_matrix() const
{
  vector<vector<char>> v;
  for (int r = 0; r < board.size(); r++)
  {
    vector<char> row(board[r].size(), '\0');
    for (int c = 0; c < board[r].size(); c++)
    {
      if (board[r][c] != '\0')
        row[c] = 'S';
    }
    v.push_back(row);
  }
  return v;
}