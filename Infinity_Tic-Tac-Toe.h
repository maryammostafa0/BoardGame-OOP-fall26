#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <deque>
#include <utility>

class Infinity_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr std::size_t MAX_MARKS = 6;

    std::deque<std::pair<int, int>> placed_marks;
    std::vector<std::optional<std::pair<int, int>>> removed_history;

public:
    Infinity_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class Infinity_UI : public bgf::ConsoleUI<char> {
public:
    Infinity_UI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};