#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class XO_5x5_Board : public bgf::Board<char> {
private:
static constexpr char BLANK = ' ';

public:
static char opponent_symbol(char s);               // for both board and ai use
XO_5x5_Board();
int count_sequence(char s) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class XO_5x5_MinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 3;   // how many moves ahead to look
    
    int evaluate(const XO_5x5_Board& board) const;
    int minimax(const XO_5x5_Board& board, int depth,
               int alpha, int beta, bool maximizing) const;

public:
    XO_5x5_MinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class XO_5x5_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    XO_5x5_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};