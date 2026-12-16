//A game on a 3x3 grid where the objective is to form the sequence "S-U-S". 
// Board: A 3x3 grid. 
//Rules: Players take turns placing either an "S" or a "U" in an empty square.
// A player must usethesameletter each turn. A player scores a point for each "S-U-S" sequence they create. 
// Winning Condition: The game ends when the board is full. The player who has createdthemost"S-U-S"sequences wins.
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;           // points of the player who places s
    int score_u = 0;           // points of the player who places U

    int count_sus() const;     // how many sus lines are on the board right now
public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char>& move) override;

    int get_score(char symbol) const { return symbol == 'S' ? score_s : score_u; }
};

class SUSMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};