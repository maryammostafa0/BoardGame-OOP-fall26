#pragma once
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_set>
#include <string>


class Word_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    void load_dict(const std::string& path);
    std::unordered_set<std::string> dict;
    bool is_word(const std::string& w) const;

public:
    Word_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 2; 
    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool maximizing) const;

public:
    WordMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};