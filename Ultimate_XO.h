#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class UltimateBoard : public bgf::Board<char>
{
private:
    char meta_board[3][3];
    int active_sub_r;
    int active_sub_c;

    bool check_sub_win(int sub_r, int sub_c, char sym) const;
    bool is_sub_full(int sub_r, int sub_c) const;

public:
    UltimateBoard();
    bool update_board(const bgf::Move<char> &move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    int get_active_sub_r() const { return active_sub_r; }
    int get_active_sub_c() const { return active_sub_c; }
    char get_meta_cell(int r, int c) const { return meta_board[r][c]; }
};

class UltimateConsoleUI : public bgf::ConsoleUI<char>
{
public:
    UltimateConsoleUI();
    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};