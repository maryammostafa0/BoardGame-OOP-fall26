#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class XO_4x4_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    XO_4x4_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI: depth-limited minimax with alpha-beta pruning.
// The game can go on forever, so a full search is impossible.
class XO_4x4_MinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;   // plies to look ahead

    char opponent_symbol() const;
    int minimax(bgf::Board<char>& board, int depth, int alpha, int beta, bool maximizing) const;

public:
    XO_4x4_MinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class XO_4x4_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    XO_4x4_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};