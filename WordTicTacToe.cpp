#include "WordTicTacToe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <utility>

// ==================== WordDictionary ====================

int WordDictionary::char_to_index(char ch)
{
    unsigned char uch = static_cast<unsigned char>(ch);
    if (std::isalpha(uch))
    {
        return std::toupper(uch) - 'A' + 1;
    }
    return 0;
}

int WordDictionary::pattern_count(char c0, char c1, char c2) const
{
    int i0 = char_to_index(c0);
    int i1 = char_to_index(c1);
    int i2 = char_to_index(c2);
    return pattern_counts[(i0 * ALPHABET_STATES + i1) * ALPHABET_STATES + i2];
}

// ==================== WordTicTacToeBoard ====================

std::shared_ptr<const WordDictionary> WordTicTacToeBoard::load_dictionary(const std::string &dict_path)
{
    auto loaded = std::make_shared<WordDictionary>();

    std::ifstream file(dict_path);
    if (!file.is_open() && dict_path == "dic.txt")
    {
        file.open("../dic.txt");
    }
    if (!file.is_open())
    {
        return loaded;
    }

    std::string token;
    while (file >> token)
    {
        std::string clean;
        clean.reserve(token.size());
        for (unsigned char ch : token)
        {
            if (std::isalpha(ch))
            {
                clean.push_back(static_cast<char>(std::toupper(ch)));
            }
        }
        if (clean.size() == 3 && loaded->words.insert(clean).second)
        {
            int a = clean[0] - 'A' + 1;
            int b = clean[1] - 'A' + 1;
            int c = clean[2] - 'A' + 1;

            for (int i0 : {0, a})
            {
                for (int i1 : {0, b})
                {
                    for (int i2 : {0, c})
                    {
                        int idx = (i0 * WordDictionary::ALPHABET_STATES + i1) * WordDictionary::ALPHABET_STATES + i2;
                        ++loaded->pattern_counts[idx];
                    }
                }
            }
        }
    }

    return loaded;
}

WordTicTacToeBoard::WordTicTacToeBoard(const std::string &dict_path)
    : bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK),
      dict(load_dictionary(dict_path))
{
}

std::optional<std::string> WordTicTacToeBoard::find_winning_word_in_matrix(
    const std::vector<std::vector<char>> &matrix,
    const WordDictionary &dictionary)
{
    if (matrix.size() != BOARD_SIZE)
        return std::nullopt;
    for (const auto &row : matrix)
    {
        if (row.size() != BOARD_SIZE)
            return std::nullopt;
    }

    for (const auto &line : LINES)
    {
        char c0 = matrix[line[0][0]][line[0][1]];
        char c1 = matrix[line[1][0]][line[1][1]];
        char c2 = matrix[line[2][0]][line[2][1]];
        if (c0 == BLANK || c1 == BLANK || c2 == BLANK)
            continue;

        std::string word{c0, c1, c2};
        if (dictionary.words.count(word) > 0)
        {
            return word;
        }
    }
    return std::nullopt;
}

bool WordTicTacToeBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    unsigned char raw_sym = static_cast<unsigned char>(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(raw_sym))
    {
        return false;
    }

    board[x][y] = static_cast<char>(std::toupper(raw_sym));
    ++n_moves;
    return true;
}

bool WordTicTacToeBoard::is_win(const bgf::Player<char> & /*player*/) const
{
    return find_winning_word().has_value();
}

bool WordTicTacToeBoard::is_draw(const bgf::Player<char> & /*player*/) const
{
    return n_moves == 9 && !find_winning_word().has_value();
}

std::vector<bgf::Move<char>> WordTicTacToeBoard::get_valid_moves(char /*symbol*/) const
{
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 9)
        return moves;

    moves.reserve((9 - n_moves) * 26);
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK)
            {
                for (char ch = 'A'; ch <= 'Z'; ++ch)
                {
                    moves.emplace_back(r, c, ch);
                }
            }
        }
    }
    return moves;
}

bool WordTicTacToeBoard::is_dictionary_loaded() const
{
    return dict && !dict->words.empty();
}

std::size_t WordTicTacToeBoard::dictionary_size() const
{
    return dict ? dict->words.size() : 0;
}

bool WordTicTacToeBoard::is_valid_word(const std::string &word) const
{
    if (!dict || word.size() != 3)
        return false;
    std::string upper;
    upper.reserve(3);
    for (unsigned char ch : word)
    {
        if (!std::isalpha(ch))
            return false;
        upper.push_back(static_cast<char>(std::toupper(ch)));
    }
    return dict->words.count(upper) > 0;
}

std::optional<std::string> WordTicTacToeBoard::find_winning_word() const
{
    if (!dict)
        return std::nullopt;
    return find_winning_word_in_matrix(board, *dict);
}

std::shared_ptr<const WordDictionary> WordTicTacToeBoard::get_dictionary() const
{
    return dict;
}

WordTicTacToeConsoleUI::WordTicTacToeConsoleUI(const std::string &dict_path)
    : bgf::ConsoleUI<char>(3),
      dict(WordTicTacToeBoard::load_dictionary(dict_path))
{
    if (!dict || dict->words.empty())
    {
        std::cout << "Warning: Could not load dictionary from '" << dict_path << "'.\n";
    }
}

void WordTicTacToeConsoleUI::display_board_matrix(const std::vector<std::vector<char>> &matrix) const
{
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    if (dict)
    {
        if (auto word = WordTicTacToeBoard::find_winning_word_in_matrix(matrix, *dict))
        {
            std::cout << "Valid 3-letter word formed: " << *word << "\n";
        }
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordTicTacToeConsoleUI::setup_players()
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
        create_player("Player 1", '1'),
        create_player("Player 2", '2')};
}

std::optional<bgf::Move<char>> WordTicTacToeConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row = 0;
    int col = 0;
    std::string letter_token;

    std::cout << "\n"
              << player.get_name()
              << ", enter row (0-2), col (0-2), and letter (A-Z): ";

    while (true)
    {
        if (!(std::cin >> row >> col >> letter_token))
        {
            if (std::cin.eof())
                return std::nullopt;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter row (0-2), col (0-2), and a single letter (A-Z): ";
            continue;
        }

        if (row < 0 || row > 2 || col < 0 || col > 2 ||
            letter_token.size() != 1 ||
            !std::isalpha(static_cast<unsigned char>(letter_token[0])))
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter row (0-2), col (0-2), and a single letter (A-Z): ";
            continue;
        }

        char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(letter_token[0])));
        return bgf::Move<char>(row, col, upper);
    }
}
