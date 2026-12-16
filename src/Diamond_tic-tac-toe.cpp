#include "Diamond_tic-tac-toe.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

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

// ==================== DiamondMinimaxPlayer ====================

static void sort_from_center(std::vector<bgf::Move<char>>& moves) {
    std::stable_sort(moves.begin(), moves.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_x() - 3) + std::abs(a.get_y() - 3) <
                std::abs(b.get_x() - 3) + std::abs(b.get_y() - 3);
        });
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const auto& cells = sim_board.get_board_matrix();
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    auto score_of = [&](char s) {
        int score = 0;
        for (int d = 0; d < 4; ++d) {
            int longest = 0;
            for (int i = 0; i < sim_board.get_rows(); ++i) {
                for (int j = 0; j < sim_board.get_columns(); ++j) {
                    int len = 0;
                    int x = i;
                    int y = j;
                    while (sim_board.in_bounds(x, y) && cells[x][y] == s) {
                        ++len;
                        x += dx[d];
                        y += dy[d];
                    }
                    longest = std::max(longest, len);
                }
            }

            if (longest >= 4) score += 10;
            else if (longest == 3) score += 5;
            else if (longest == 2) score += 1;
        }
        return score;
    };

    return score_of(this->symbol) - score_of(opponent_symbol());
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return evaluate(sim_board);

    char current = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(current);
    sort_from_center(moves);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false, alpha, beta));
            sim_board.undo_move(move);

            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true, alpha, beta));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;
    sort_from_center(candidates);

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false, -100000, 100000);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== Diamond_UI ====================

Diamond_UI::Diamond_UI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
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