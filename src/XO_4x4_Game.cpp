#include "XO_4x4_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>

namespace {
    // The four directions a token can slide: up, down, left, right
    constexpr int STEPS[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    // The four directions a line of three can run: right, down, down-right, down-left
    constexpr int LINE_DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
}

// ==================== XO_4x4_Board ====================

XO_4x4_Board::XO_4x4_Board()
    : bgf::Board<char>(4, 4, BLANK) {
    // Starting positions (four tokens each)
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool XO_4x4_Board::update_board(const bgf::Move<char>& move) {
    // This is a sliding game, so every move must say where the token comes from
    if (!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    char sym = move.get_symbol();

    if (sym != 'X' && sym != 'O') return false;
    if (!in_bounds(x, y) || !in_bounds(fx, fy)) return false;
    if (board[fx][fy] != sym) return false;                        // must move one of your own tokens
    if (board[x][y] != BLANK) return false;                        // destination must be empty
    if (std::abs(x - fx) + std::abs(y - fy) != 1) return false;    // exactly one step, no diagonals

    board[fx][fy] = BLANK;
    board[x][y] = sym;
    ++n_moves;   // counts turns played
    return true;
}

bool XO_4x4_Board::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || !in_bounds(fx, fy)) return false;
    if (board[x][y] != sym || board[fx][fy] != BLANK) return false;

    board[x][y] = BLANK;     // the token goes back to where it came from
    board[fx][fy] = sym;
    --n_moves;
    return true;
}

bool XO_4x4_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Try a line of three starting from every cell, in every direction
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (const auto& d : LINE_DIRS) {
                int ei = i + 2 * d[0];
                int ej = j + 2 * d[1];
                if (!in_bounds(ei, ej)) continue;   // the line would leave the board

                if (board[i][j] == s &&
                    board[i + d[0]][j + d[1]] == s &&
                    board[ei][ej] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

// The assignment does not define a draw for this game. A draw is only used here
// when the next player is completely blocked (cannot move), so the game never gets stuck.
bool XO_4x4_Board::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opp).empty();
}

std::unique_ptr<bgf::Board<char>> XO_4x4_Board::clone() const {
    return std::make_unique<XO_4x4_Board>(*this);
}

std::vector<bgf::Move<char>> XO_4x4_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) continue;     // only this player's tokens

            for (const auto& s : STEPS) {
                int ni = i + s[0];
                int nj = j + s[1];
                if (in_bounds(ni, nj) && board[ni][nj] == BLANK) {
                    moves.emplace_back(ni, nj, symbol, i, j);   // destination, symbol, origin
                }
            }
        }
    }
    return moves;
}

// ==================== XO_4x4_MinimaxPlayer ====================

XO_4x4_MinimaxPlayer::XO_4x4_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char XO_4x4_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XO_4x4_MinimaxPlayer::minimax(bgf::Board<char>& board, int depth, int alpha, int beta, bool maximizing) const {
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (board.is_win(*this)) return 10 - depth;       // the AI has three in a row
    if (board.is_win(opp_probe)) return depth - 10;   // the opponent has three in a row
    if (depth >= MAX_DEPTH) return 0;                 // looked far enough, call it even

    char mover = maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(mover);
    if (moves.empty()) return 0;                      // the player to move is blocked

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            board.update_board(move);
            best = std::max(best, minimax(board, depth + 1, alpha, beta, false));
            board.undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;                 // prune
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            board.update_board(move);
            best = std::min(best, minimax(board, depth + 1, alpha, beta, true));
            board.undo_move(move);
            beta = std::min(beta, best);
            if (beta <= alpha) break;                 // prune
        }
        return best;
    }
}

std::optional<bgf::Move<char>> XO_4x4_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* real = this->get_board_ptr();
    if (!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = real->clone();   // play on a copy
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> best_moves;
    int best_score = std::numeric_limits<int>::min();

    for (const auto& move : sim->get_valid_moves(this->symbol)) {
        sim->update_board(move);
        int score = minimax(*sim, 1, std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false);   // the opponent moves next
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);               // keep ties, then pick one at random
        }
    }
    if (best_moves.empty()) return std::nullopt;

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

// ==================== XO_4x4_ConsoleUI ====================

XO_4x4_ConsoleUI::XO_4x4_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XO_4x4_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XO_4x4_MinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> XO_4x4_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter FROM row, FROM column, TO row, TO column (0 to 3): ";

    while (!(std::cin >> fx >> fy >> x >> y) ||
        fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
        x < 0 || x > 3 || y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }

    // destination (x, y), the player's symbol, and where the token comes from
    return bgf::Move<char>(x, y, player.get_symbol(), fx, fy);
}