 //Introduction: A 2D version of the classic game Connect Four where players mark a gridinsteadofdropping counters.  
//Board: A 6 x 7 grid (six rows, seven columns). 
// Rules: The first player places an 'X' in the bottom-most square of any column. Subsequent playerstaketurns placing their mark in the lowest available square of any column. 
// Winning Condition: The first player to get four of their marks in a row horizontally, vertically, ordiagonallywins
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
class FourInRowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int find_landing_row(int col) const;   // check where a piece dropped in lands or returns -1 ( column doesnt exis or is full)
    bool has_four(char symbol) const;      //to cehck if row has 4 in a line 
public:
    FourInRowBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;   // copy of the board for the AI
    bool undo_move(const bgf::Move<char>& move) override;       // removes the top piece of the move's column
};

class FourinrowMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 5;   // how many moves ahead it looks

    char opponent_symbol() const;
    int evaluate_window(const std::vector<char>& window) const;
    int evaluate_board(const FourInRowBoard& board) const;
    int minimax(FourInRowBoard& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    FourinrowMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class FourInRowConsoleUI : public bgf::ConsoleUI<char> {
public:
   void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
}; 
