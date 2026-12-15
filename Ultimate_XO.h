#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class UltimateBoard : public bgf::Board<char>
{
private:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

public:
    UltimateBoard(int rows, int columns, std::array<std::shared_ptr<bgf::Player<char>>, 2> players);
    bool update_board(const bgf::Move<char> &move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
};

class UltimateConsoleUI : public bgf::ConsoleUI<char>
{
public:
    UltimateConsoleUI(int cell_width);
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};

class MiniXOConsoleUI : public bgf::ConsoleUI<char>
{
    int board_row;
    int board_column;

public:
    MiniXOConsoleUI(int row, int column);
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    int get_board_row();
    int get_board_column();
};
