#include "Word_Game.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <cctype>
#include <random>

// ==================== Word_Board ====================



void Word_Board::load_dict(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open dictionary file: " << path << std::endl;
        return;
    }
    std::string word;
    while (file >> word) {
        dict.insert(word);
    }
}

bool Word_Board::is_word(const std::string& w) const {      // for the winning conditions :)
    return dict.find(w) != dict.end();
}

Word_Board::Word_Board()
    : bgf::Board<char>(3, 3, BLANK) {
        load_dict("dic.txt");
        if (dict.empty()){
            std::cerr << "File not found or empty" << std::endl;
        }
}

bool Word_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 'A' || sym > 'Z') {         // extra cnsitions to make sure its only letter allowed inbounds :)  
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Word_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

char a,b,c;
bool Word_Board::is_win(const bgf::Player<char>& player) const {

    for (int i = 0; i < 3; ++i) {     // horizontal
        a = board[i][0];
        b = board[i][1];
        c = board[i][2];
        if (is_word({a, b, c})) {
            return true;
        }
    }

    for (int j = 0; j < 3; ++j) {     // vertical
        a = board[0][j];
        b = board[1][j];
        c = board[2][j];
        if (is_word({a, b, c})) {
            return true;
        }
    }

    a = board[0][0];                   // diagonal to the rught
    b = board[1][1];
    c = board[2][2];
    if (is_word({a, b, c})) {
        return true;
    }

    a = board[0][2];                  // diagonal to the left
    b = board[1][1];
    c = board[2][0];
    if (is_word({a, b, c})) {
        return true;
    }

    return false;
}

bool Word_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Word_Board::clone() const {
    return std::make_unique<Word_Board>(*this);
}

std::vector<bgf::Move<char>> Word_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; ++c) {     // add another loop to go through all letters and use on the board instead of player symbol 
                    moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return moves;
}

// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


int WordMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool maximizing) const {


    if (sim_board.is_win(*this)) 
        return maximizing ? (depth -10 ) : (10 - depth);

    if (sim_board.get_n_moves() == 9 || depth >= MAX_DEPTH)   // a draw // full board w no valid words
        return 0; // Draw

    if (maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> best_moves;
    int best_score = std::numeric_limits<int>::min();


    for (const auto& move : sim_board->get_valid_moves(this->symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }
    if (best_moves.empty()) return std::nullopt;

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n " << player.get_name() << ", enter letter (A-Z) for your move: ";
    
    char letter = ' ';
    while (true) {
        std::cin >> letter;
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter))); // casting to unsigned char to avoid an int 
        if (!(letter >= 'A' && letter <= 'Z')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a letter (A-Z): ";
        } else {
            break;
        }
    }
    
    std::cout << "\n enter x and y (0 to 2): ";
    
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, letter);
}
