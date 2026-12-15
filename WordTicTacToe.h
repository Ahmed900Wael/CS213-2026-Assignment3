#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

struct WordDictionary
{
    static constexpr int ALPHABET_STATES = 27; // 0 = BLANK, 1..26 = 'A'..'Z'
    std::unordered_set<std::string> words;
    std::array<std::uint16_t, ALPHABET_STATES * ALPHABET_STATES * ALPHABET_STATES> pattern_counts{};

    static int char_to_index(char ch);
    int pattern_count(char c0, char c1, char c2) const;
};

class WordTicTacToeBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    static constexpr int BOARD_SIZE = 3;

    std::shared_ptr<const WordDictionary> dict;

public:
    static constexpr int LINES[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}};

    WordTicTacToeBoard(const std::string &dict_path = "dic.txt");

    static std::shared_ptr<const WordDictionary> load_dictionary(const std::string &dict_path = "dic.txt");
    static std::optional<std::string> find_winning_word_in_matrix(
        const std::vector<std::vector<char>> &matrix,
        const WordDictionary &dictionary);

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>>
    get_valid_moves(char symbol) const override;

    bool is_dictionary_loaded() const;
    std::size_t dictionary_size() const;
    bool is_valid_word(const std::string &word) const;
    std::optional<std::string> find_winning_word() const;
    std::shared_ptr<const WordDictionary> get_dictionary() const;
};
class WordTicTacToeConsoleUI : public bgf::ConsoleUI<char>
{
private:
    std::shared_ptr<const WordDictionary> dict;

public:
    explicit WordTicTacToeConsoleUI(const std::string &dict_path = "dic.txt");

    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
