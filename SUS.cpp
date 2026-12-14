#include "SUS.h"
#include <iostream>
#include <limits>

// ============= SUSBoard =========
SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) { // createsa 3x3 board filled with blankcells
}
// counts the sus lines on the board 
int SUSBoard::count_sus() const {
    int count = 0;

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') ++count;  // rowi
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') ++count;  // columni
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') ++count;      // diagonals
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') ++count;      

    return count;
}
//places the letter and gives the mover a point for every susline it created
bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'S' && sym != 'U')) {
        return false;
    }

    int before = count_sus();           // see how many sus lines  competled before this move
    board[x][y] = sym;
    ++n_moves;
    int gained = count_sus() - before;  // lines this move completed

    if (sym == 'S') score_s += gained;         
    else score_u += gained;
    return true;
}

// The game ends when the board is full the player that completed most sus lines wins
bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(s) > get_score(opp);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(s) < get_score(opp);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(s) == get_score(opp);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ========== SUSConsoleUI ==================
std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);
        while (type == bgf::PlayerType::AI) {            
            display_message("Smart AI isn't available for this game. Choose 1 or 2.");
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}
// The letter comes from the player// so the user only types a row and a column.
std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: "; }
    return bgf::Move<char>(x, y, player.get_symbol());
}