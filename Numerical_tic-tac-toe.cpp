#include "Numerical_Tic-Tac-Toe.h"
#include <iostream>
#include <limits>

static bool is_odd_number(char c) {
    return (c - '0') % 2 == 1;
}

static bool is_used(const std::vector<std::vector<char>>& cells, char num) {
    for (const auto& row : cells) {
        for (char c : row) {
            if (c == num) {
                return true;
            }
        }
    }
    return false;
}

Numerical_Board::Numerical_Board()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool Numerical_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (num < '1' || num > '9') {
        return false;
    }

    bool x_turn = (n_moves % 2 == 0);
    if (is_odd_number(num) != x_turn) {
        return false;
    }

    if (is_used(board, num)) {
        return false;
    }

    board[x][y] = num;
    ++n_moves;
    return true;
}

bool Numerical_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Numerical_Board::has_line_of_15() const {
    auto adds_to_15 = [](char a, char b, char c) {
        if (a == ' ' || b == ' ' || c == ' ') {
            return false;
        }
        return (a - '0') + (b - '0') + (c - '0') == 15;
        };

    for (int i = 0; i < 3; ++i) {
        if (adds_to_15(board[i][0], board[i][1], board[i][2]) ||
            adds_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return adds_to_15(board[0][0], board[1][1], board[2][2]) ||
        adds_to_15(board[0][2], board[1][1], board[2][0]);
}

bool Numerical_Board::is_win(const bgf::Player<char>& player) const {
    char last_player = (n_moves % 2 == 1) ? 'X' : 'O';
    return player.get_symbol() == last_player && has_line_of_15();
}

bool Numerical_Board::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_line_of_15();
}

std::unique_ptr<bgf::Board<char>> Numerical_Board::clone() const {
    return std::make_unique<Numerical_Board>(*this);
}

std::vector<bgf::Move<char>> Numerical_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (char num = '1'; num <= '9'; ++num) {
        if (is_odd_number(num) != (symbol == 'X') || is_used(board, num)) {
            continue;
        }

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

Numerical_UI::Numerical_UI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Numerical_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not available in this game. Please choose again.\n";
            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (odd numbers)", 'X'),
        create_player("Player 2 (even numbers)", 'O')
    };
}

std::optional<bgf::Move<char>> Numerical_UI::get_human_move(const bgf::Player<char>& player) {
    std::cout << "\n" << player.get_name() << ", your numbers left:";

    const bgf::Board<char>* b = player.get_board_ptr();
    for (char num = '1'; num <= '9'; ++num) {
        bool mine = is_odd_number(num) == (player.get_symbol() == 'X');
        if (mine && !(b && is_used(b->get_board_matrix(), num))) {
            std::cout << " " << num;
        }
    }

    int x, y, n;
    std::cout << "\nEnter x, y (0 to 2) and the number: ";

    while (!(std::cin >> x >> y >> n) ||
        x < 0 || x > 2 || y < 0 || y > 2 || n < 1 || n > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x and y between 0 and 2, then a number from 1 to 9: ";
    }

    return bgf::Move<char>(x, y, static_cast<char>('0' + n));
}