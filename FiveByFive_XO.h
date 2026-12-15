#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class TicTacToe5x5Board : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr int BOARD_SIZE = 5;
    static constexpr int MAX_MOVES = 24;

    static char other_symbol(char symbol);

public:
    TicTacToe5x5Board();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int count_sequences(char symbol) const;
    static int count_sequences_in_matrix(const std::vector<std::vector<char>> &matrix, char symbol);
};

class TicTacToe5x5ConsoleUI : public bgf::ConsoleUI<char>
{
public:
    TicTacToe5x5ConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
