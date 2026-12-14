#include "Four-in-a-row.h"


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
                
                display_message("Smart AI isn't available yet. Choose 1 or 2.");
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