#include "Infinity_Tic-Tac-Toe.h"
#include <iostream>
#include <limits>

// ==================== Infinity_Board ====================

Infinity_Board::Infinity_Board()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool Infinity_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    std::optional<std::pair<int, int>> removed;

    if (placed_marks.size() == MAX_MARKS) {
        removed = placed_marks.front();
        board[removed->first][removed->second] = BLANK;
        placed_marks.pop_front();
        --n_moves;  
    }

    board[x][y] = sym;
    placed_marks.emplace_back(x, y);
    removed_history.push_back(removed);
    ++n_moves;
    return true;
}

bool Infinity_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || placed_marks.empty() || removed_history.empty()) {
        return false;
    }
    if (placed_marks.back() != std::make_pair(x, y)) {
        return false;
    }

    board[x][y] = BLANK;
    placed_marks.pop_back();
    --n_moves;

    auto removed = removed_history.back();
    removed_history.pop_back();

    if (removed) {
        board[removed->first][removed->second] = move.get_symbol();
        placed_marks.push_front(*removed);
        ++n_moves;
    }
    return true;
}

bool Infinity_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool Infinity_Board::is_draw(const bgf::Player<char>&) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> Infinity_Board::clone() const {
    return std::make_unique<Infinity_Board>(*this);
}

std::vector<bgf::Move<char>> Infinity_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== Infinity_UI ====================

Infinity_UI::Infinity_UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Infinity_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not available in this game. Please choose again.\n";
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Infinity_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}