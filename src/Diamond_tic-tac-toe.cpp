#include "Diamond_tic-tac-toe.h"
#include <cstdlib>
#include <iostream>
#include <limits>

static bool in_diamond(int x, int y) {
    return std::abs(x - 3) + std::abs(y - 3) <= 3;
}

// ==================== Diamond_Board ====================

Diamond_Board::Diamond_Board()
    : bgf::Board<char>(7, 7, BLANK) {
}

bool Diamond_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (sym != 'X' && sym != 'O') {
        return false;
    }

    if (!in_bounds(x, y) || !in_diamond(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Diamond_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != sym) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Diamond_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    bool has_three[4] = {false, false, false, false};
    bool has_four[4] = {false, false, false, false};

    for (int d = 0; d < 4; ++d) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                int len = 0;
                int x = i;
                int y = j;
                while (in_bounds(x, y) && board[x][y] == s) {
                    ++len;
                    x += dx[d];
                    y += dy[d];
                }

                if (len >= 3) has_three[d] = true;
                if (len >= 4) has_four[d] = true;
            }
        }
    }

    for (int a = 0; a < 4; ++a) {
        for (int b = 0; b < 4; ++b) {
            if (a != b && has_three[a] && has_four[b]) {
                return true;
            }
        }
    }
    return false;
}

bool Diamond_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Diamond_Board::clone() const {
    return std::make_unique<Diamond_Board>(*this);
}

std::vector<bgf::Move<char>> Diamond_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (in_diamond(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== Diamond_UI ====================

Diamond_UI::Diamond_UI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_UI::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Diamond_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void Diamond_UI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    int n = static_cast<int>(matrix.size());
    int step = cell_width + 1;

    auto cells_in_row = [&](int i) {
        int count = 0;
        for (int j = 0; j < n; ++j) {
            if (in_diamond(i, j)) ++count;
        }
        return count;
    };

    auto print_line = [&](int cells) {
        std::cout << std::string((n - cells) * step / 2, ' ')
            << std::string(cells * step + 1, '-') << "\n";
    };

    std::cout << "\n";
    print_line(cells_in_row(0));

    for (int i = 0; i < n; ++i) {
        int cells = cells_in_row(i);
        std::cout << std::string((n - cells) * step / 2, ' ') << "|";

        for (int j = 0; j < n; ++j) {
            if (!in_diamond(i, j)) continue;

            std::string text;
            if (matrix[i][j] == ' ') {
                text = std::to_string(i) + "," + std::to_string(j);
            }
            else {
                text = std::string(1, matrix[i][j]);
            }

            int space = cell_width - static_cast<int>(text.size());
            std::cout << std::string(space / 2, ' ') << text
                << std::string(space - space / 2, ' ') << "|";
        }
        std::cout << "\n";

        if (i + 1 < n) {
            int next = cells_in_row(i + 1);
            print_line(cells > next ? cells : next);
        }
        else {
            print_line(cells);
        }
    }
    std::cout << std::endl;
}
