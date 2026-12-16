#include "Four-in-a-row.h"
#include <algorithm>
#include <iomanip>
#include <limits>

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) { // creates a 6x7 board filled with blank cells
}
int FourInRowBoard::find_landing_row(int col) const {
    if (col < 0 || col >= columns) {
        return -1; // column doesnt exist
    }
    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][col] == BLANK) {
            return row; // found the landing row
        }
    }
    return -1; // elsecolumn is full
}
bool FourInRowBoard::has_four(char symbol) const {
    // Check horizontal
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col <= columns - 4; ++col) {
            if (board[row][col] == symbol && board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol && board[row][col + 3] == symbol) {
                return true;
            }
        }
    }
    // Check vertical
    for (int col = 0; col < columns; ++col) {
        for (int row = 0; row <= rows - 4; ++row) {
            if (board[row][col] == symbol && board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol && board[row + 3][col] == symbol) {
                return true;
            }
        }
    }
    // Check diagonal (bottom-left to top-right)
    for (int row = 3; row < rows; ++row) {
        for (int col = 0; col <= columns - 4; ++col) {
            if (board[row][col] == symbol && board[row - 1][col + 1] == symbol &&
                board[row - 2][col + 2] == symbol && board[row - 3][col + 3] == symbol) {
                return true;
            }
        }
    }
    // Check diagonal (top-left to bottom-right)
    for (int row = 0; row <= rows - 4; ++row) {
        for (int col = 0; col <= columns - 4; ++col) {
            if (board[row][col] == symbol && board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol && board[row + 3][col + 3] == symbol) {
                return true;
            }
        }
    }
    return false;
}
bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y(); // column is represented by y
    char sym = move.get_symbol();

    int landing_row = find_landing_row(col);
    if (landing_row == -1) {
        return false; // invalid move
    }
    board[landing_row][col] = sym;
    ++n_moves;
    return true;
}
bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
} 
bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !has_four(player.get_symbol());
}
std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);

    for (int j = 0; j < columns; ++j) {
        int i = find_landing_row(j);
        if (i != -1) {
            moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
} 
 std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const {
    return std::make_unique<FourInRowBoard>(*this);
}
bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;
    for (int row = 0; row < rows; ++row) {          // find the top piece in this column
        if (board[row][col] != BLANK) {
            board[row][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;                                   // column was empty
}
// ==================== FourinrowMinimaxPlayer ==================
 FourinrowMinimaxPlayer::FourinrowMinimaxPlayer( std::string name, char symbol)
  : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}
// Get opponent's symbol
char FourinrowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
// Evaluate one group of four cells

int FourinrowMinimaxPlayer::evaluate_window(
    const std::vector<char>& window) const {
    int ai_count = 0;
    int opp_count = 0;
    int empty_count = 0;

    for (char cell : window) {
        if (cell == this->symbol)
            ai_count++;
        else if (cell == opponent_symbol())
            opp_count++;
        else
            empty_count++;
    }
    if (ai_count == 3 && empty_count == 1)
        return 100;

    if (ai_count == 2 && empty_count == 2)
        return 10;

    if (ai_count == 1 && empty_count == 3)
        return 1;

    if (opp_count == 3 && empty_count == 1)
        return -100;

    if (opp_count == 2 && empty_count == 2)
        return -10;

    if (opp_count == 1 && empty_count == 3)
        return -1;
    return 0;
}
// Evaluate the entire board 
int FourinrowMinimaxPlayer::evaluate_board(
    const FourInRowBoard& board) const {
    int score = 0;
    std::vector<char> window;
    // horizontal (cehcks if row has 4 in a row)
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            window.clear();
            for (int i = 0; i < 4; i++)
                window.push_back(board.get_cell(r, c + i));

            score += evaluate_window(window);
        }
    }
    // vertical (check if column has 4 in a row) (checks in fours in all rows )
    for (int r = 0; r < 3; r++) { 
        for (int c = 0; c < 7; c++) {
            window.clear();
            for (int i = 0; i < 4; i++)
                window.push_back(board.get_cell(r + i, c));

            score += evaluate_window(window);
        }
    }
    // diagonal (down-right)
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            window.clear();
            for (int i = 0; i < 4; i++)
                window.push_back(board.get_cell(r + i, c + i));

            score += evaluate_window(window);
        }
    }
    //dagonal (up-right)
    for (int r = 3; r < 6; r++) {
        for (int c = 0; c < 4; c++) {

            window.clear();

            for (int i = 0; i < 4; i++)
                window.push_back(board.get_cell(r - i, c + i));

            score += evaluate_window(window);
        }
    }
    return score;
}
// Minimax with Alpha-Beta Pruning (help minimax avoid searching branches that won't be chosen)
int FourinrowMinimaxPlayer::minimax( FourInRowBoard& sim_board,int depth,bool is_maximizing,int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe( "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    // Ch
    if (sim_board.is_win(self_probe))
        return 100000 - depth; //prefers winning sooner

    if (sim_board.is_win(opp_probe))
        return -100000 + depth; //prefers loosing later 

    if (sim_board.is_draw(self_probe))
        return 0;

    // Stop at maximum depth
    if (depth == MAX_DEPTH)
        return evaluate_board(sim_board);

    // AI's turn ----> maximize score
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move :sim_board.get_valid_moves(this->symbol)) { //tries every valid move for ai
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, false, alpha, beta);  //explroing opponents move
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);

            alpha = std::max(alpha, best_score); //update best ai score

            if (beta <= alpha) //stop exploring if branch cannot be better than previously explored branches
                break;
        }
        return best_score;
    }
    //pponent's turn --> find minimum possible score
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) { // try everyvalid move for opponent
            sim_board.update_board(move);

            int score = minimax( sim_board, depth + 1, true, alpha, beta); //explore what ai would do after
            sim_board.undo_move(move);

            best_score = std::min(best_score, score);

            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }
        return best_score;
    }
}
// Choose the best move
std::optional<bgf::Move<char>>
FourinrowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();  
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();             //cloning board to try moves without affecting actualy board

    if (!sim_board)
        return std::nullopt;

    auto* four_board = dynamic_cast<FourInRowBoard*>(sim_board.get()); //convert cloned board to fourinrow board

    if (!four_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = four_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();       //initialize best score and move
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) { // try every possible first move 
        four_board->update_board(move);
    
        int score = minimax(*four_board, 1, false, std::numeric_limits<int>::min(), std::numeric_limits<int>::max()); //look at future moves
        four_board->undo_move(move); //restore board before trying next move

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move; //return ais chosen move
}
// ============= FourInRowConsoleUI ====================
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        while (true) {
            bgf::PlayerType type = prompt_player_type(label);
            switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            case bgf::PlayerType::AI:
                return std::make_shared<FourinrowMinimaxPlayer>(name, symbol);
                break;
            }
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
 //overriding display board matrix to fix display issue 
void FourInRowConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width) << j << "  "; //difference is here cellwidth instead of cellwidth +1 and "  "
                                                         //setw(3) puts digit in third post then tw "  " after it
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}
std::optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter a column (0 to 6): ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }
    // x is a placeholder (0); update_board ignores it and finds the real row
    return bgf::Move<char>(0, y, player.get_symbol());
    
}