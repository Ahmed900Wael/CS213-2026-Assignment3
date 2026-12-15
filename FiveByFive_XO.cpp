#include "FiveByFive_XO.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

// ==================== TicTacToe5x5Board ====================

TicTacToe5x5Board::TicTacToe5x5Board()
    : bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK)
{
}

char TicTacToe5x5Board::other_symbol(char symbol)
{
    return (symbol == 'X') ? 'O' : 'X';
}

bool TicTacToe5x5Board::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (n_moves >= MAX_MOVES || !in_bounds(x, y) || board[x][y] != BLANK || (sym != 'X' && sym != 'O'))
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int TicTacToe5x5Board::count_sequences_in_matrix(const std::vector<std::vector<char>> &matrix, char symbol)
{
    if (matrix.size() != BOARD_SIZE)
        return 0;
    for (const auto &row : matrix)
    {
        if (row.size() != BOARD_SIZE)
            return 0;
    }

    static constexpr int DIRS[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int count = 0;

    for (const auto &dir : DIRS)
    {
        int dr = dir[0];
        int dc = dir[1];
        for (int r = 0; r < BOARD_SIZE; ++r)
        {
            for (int c = 0; c < BOARD_SIZE; ++c)
            {
                int r2 = r + 2 * dr;
                int c2 = c + 2 * dc;
                if (r2 >= 0 && r2 < BOARD_SIZE && c2 >= 0 && c2 < BOARD_SIZE &&
                    matrix[r][c] == symbol &&
                    matrix[r + dr][c + dc] == symbol &&
                    matrix[r2][c2] == symbol)
                {
                    ++count;
                }
            }
        }
    }

    return count;
}

int TicTacToe5x5Board::count_sequences(char symbol) const
{
    return count_sequences_in_matrix(board, symbol);
}

bool TicTacToe5x5Board::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < MAX_MOVES)
        return false;
    char s = player.get_symbol();
    return count_sequences(s) > count_sequences(other_symbol(s));
}

bool TicTacToe5x5Board::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < MAX_MOVES)
        return false;
    char s = player.get_symbol();
    return count_sequences(s) < count_sequences(other_symbol(s));
}

bool TicTacToe5x5Board::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < MAX_MOVES)
        return false;
    char s = player.get_symbol();
    return count_sequences(s) == count_sequences(other_symbol(s));
}

std::vector<bgf::Move<char>> TicTacToe5x5Board::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= MAX_MOVES)
        return moves;

    moves.reserve(BOARD_SIZE * BOARD_SIZE - n_moves);
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK)
            {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

TicTacToe5x5ConsoleUI::TicTacToe5x5ConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

void TicTacToe5x5ConsoleUI::display_board_matrix(const std::vector<std::vector<char>> &matrix) const
{
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    int x_score = TicTacToe5x5Board::count_sequences_in_matrix(matrix, 'X');
    int o_score = TicTacToe5x5Board::count_sequences_in_matrix(matrix, 'O');
    std::cout << "3-in-a-row count -> X: " << x_score << " | O: " << o_score << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TicTacToe5x5ConsoleUI::setup_players()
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
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        default:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> TicTacToe5x5ConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row = 0;
    int col = 0;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 4 || col < 0 || col > 4)
    {
        if (std::cin.eof())
            return std::nullopt;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
