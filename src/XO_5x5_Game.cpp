#include "XO_5x5_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XO_5x5_Board ====================

int XO_5x5_Board::count_sequence(char s) const { // char s replaces  char s = player.get_symbol();
    int count = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j){
        if (board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s) {  // horizontal
            count += 1;
        } 

        if (board[j][i] == s && board[j+1][i] == s && board[j+2][i] == s) {  // vertical
            count += 1;
        }
        }
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j){
        if (board[i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s) {  // diagnoal to the right
            count +=1;
        }

        if
            (board[i][4-j] == s && board[i+1][3-j] == s && board[i+2][2-j] == s) {  // diagonal to the left
            count += 1;
        }
        }
    } return count;
}

char XO_5x5_Board::opponent_symbol(char s) {
    return (s== 'X') ? 'O' : 'X';
}

XO_5x5_Board::XO_5x5_Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool XO_5x5_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

// empty cells = 25 - n_moves
bool XO_5x5_Board::is_win(const bgf::Player<char>& player) const {
    return ( n_moves == 24 && count_sequence(player.get_symbol()) > count_sequence(opponent_symbol(player.get_symbol())));
}


bool XO_5x5_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 24 && count_sequence(player.get_symbol()) == count_sequence(opponent_symbol(player.get_symbol()));  // 24 cause the total moves to play are only 24 as stated yk
}

bool XO_5x5_Board::is_lose(const bgf::Player<char>& player) const {
    return ( n_moves == 24 && count_sequence(player.get_symbol()) < count_sequence(opponent_symbol(player.get_symbol())));
}

std::unique_ptr<bgf::Board<char>> XO_5x5_Board::clone() const {           
    return std::make_unique<XO_5x5_Board>(*this);
}

std::vector<bgf::Move<char>> XO_5x5_Board::get_valid_moves(char symbol) const {   //???
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);   // 25 cause its a 5x5 borad so 25 avaliable cells to choose from :)

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XO_5x5_MinimaxPlayer ====================  // ai opp

XO_5x5_MinimaxPlayer::XO_5x5_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


int XO_5x5_MinimaxPlayer::evaluate(const XO_5x5_Board& board) const{
    return board.count_sequence(symbol) - board.count_sequence(XO_5x5_Board::opponent_symbol(symbol));
}

int XO_5x5_MinimaxPlayer::minimax(const XO_5x5_Board& board, int depth,
                                  int alpha, int beta, bool maximizing) const {      

    if (board.get_n_moves() >= 24 || depth == 0) {
        return evaluate(board);
    }

    char mover = maximizing ? symbol : XO_5x5_Board::opponent_symbol(symbol);

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : board.get_valid_moves(mover)) {
            XO_5x5_Board next = board;          // copy, so the original is untouched
            next.update_board(move);
            best = std::max(best, minimax(next, depth - 1, alpha, beta, false));
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;           // prune: the opponent will avoid this branch
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : board.get_valid_moves(mover)) {
            XO_5x5_Board next = board;
            next.update_board(move);
            best = std::min(best, minimax(next, depth - 1, alpha, beta, true));
            beta = std::min(beta, best);
            if (beta <= alpha) break;           // prune: we already have something better
        }
        return best;
    }
}
std::optional<bgf::Move<char>> XO_5x5_MinimaxPlayer::choose_move() {
    // get_board_ptr() is a Board<char>*, so cast it to our own board type
    const XO_5x5_Board* real = dynamic_cast<const XO_5x5_Board*>(get_board_ptr());
    if (!real) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : real->get_valid_moves(symbol)) {
        XO_5x5_Board next = *real;              // try the move on a copy
        next.update_board(move);
        int score = minimax(next, MAX_DEPTH - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(), false);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== XO_5x5_ConsoleUI ====================

XO_5x5_ConsoleUI::XO_5x5_ConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> XO_5x5_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XO_5x5_MinimaxPlayer>(name, symbol);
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
std::optional<bgf::Move<char>> XO_5x5_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}