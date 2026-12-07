#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class MemoryConsole : public bgf::ConsoleUI<char>
{
public:
    MemoryConsole(int cell_width = 3);
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};

class Memory_board : public bgf::Board<char>
{
public:
    Memory_board(int rows = 3, int columns = 3);
    bool update_board(const bgf::Move<char> &move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    bool is_win(const bgf::Player<char> &player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};