#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
// ---- One header per game (file names taken from your headers/ folder) ----
#include "SUS.h"
#include "four-in-a-row.h"
#include "XO_5x5_Game.h"
#include "Word_Game.h"
#include "Misere_tic-tac-toe.h"
#include "Diamond_tic-tac-toe.h"
#include "XO_4x4_Game.h"
#include "Pyramid_Game.h"
#include "Numerical_tic-tac-toe.h"
#include "Memory_Tic-Tac-Toe.h"
#include "Infinity_Tic-Tac-Toe.h"

// ============================================================
// How a human makes a move in each game
//   CELL   : click a cell                              (most games)
//   LETTER : pick a letter in the box, then click a cell   (Word)
//   NUMBER : pick a number in the box, then click a cell   (Numerical)
//   COLUMN : click any cell of a column, the mark drops    (Four-in-a-row)
//   SLIDE  : click your token, then the empty cell next to it (4x4)
// ============================================================
enum class InputMode { CELL, LETTER, NUMBER, COLUMN, SLIDE };

// ============================================================
// Game registry: one line per game.
// A GameDef tells the GUI how to build the board, how to build the smart AI
// (nullptr if the game has none), which two symbols the players use,
// and how a human enters a move.
// ============================================================
struct GameDef {
    std::string name;
    std::function<std::shared_ptr<bgf::Board<char>>()> makeBoard;
    std::function<std::shared_ptr<bgf::Player<char>>(const std::string&, char)> makeAI;
    char sym1;
    char sym2;
    InputMode mode = InputMode::CELL;
};

template <typename BoardT>
std::shared_ptr<bgf::Board<char>> makeBoardOf() {
    return std::make_shared<BoardT>();
}

template <typename AIT>
std::shared_ptr<bgf::Player<char>> makeAIOf(const std::string& name, char symbol) {
    return std::make_shared<AIT>(name, symbol);
}

// RENAME marks a class name I had to guess: open that game's header, find the class that
// inherits from bgf::Board<char> (and the smart AI class, if you made one) and fix the line.
std::vector<GameDef> g_games = {
    { "SUS",                  makeBoardOf<SUSBoard>,        nullptr,                          'S', 'U' },                      // RENAME board, symbols, AI
    { "Four-in-a-row",        makeBoardOf<FourInRowBoard>,  nullptr,                          'X', 'O', InputMode::COLUMN },   // RENAME board, AI
    { "5 x 5 Tic-Tac-Toe",    makeBoardOf<XO_5x5_Board>,    makeAIOf<XO_5x5_MinimaxPlayer>,   'X', 'O' },
    { "Word Tic-Tac-Toe",     makeBoardOf<Word_Board>,      makeAIOf<WordMinimaxPlayer>,      '1', '2', InputMode::LETTER },
    { "Misere Tic-Tac-Toe",   makeBoardOf<Misere_Board>,     nullptr,                          'X', 'O' },                      // RENAME board, AI
    { "Diamond Tic-Tac-Toe",  makeBoardOf<Diamond_Board>,    nullptr,                          'X', 'O' },                      // RENAME board, AI
    { "4 x 4 Tic-Tac-Toe",    makeBoardOf<XO_4x4_Board>,    makeAIOf<XO_4x4_MinimaxPlayer>,   'X', 'O', InputMode::SLIDE },
    { "Pyramid Tic-Tac-Toe",  makeBoardOf<PyramidBoard>,    makeAIOf<PyramidMinimaxPlayer>,   'X', 'O' },
    { "Numerical Tic-Tac-Toe", makeBoardOf<Numerical_Board>, nullptr,                          '1', '2', InputMode::NUMBER },   // RENAME board, symbols, AI
    { "Memory Tic-Tac-Toe",   makeBoardOf<MemoryBoard>,     nullptr,                          'X', 'O' },                      // RENAME board, AI
    { "Infinity Tic-Tac-Toe", makeBoardOf<Infinity_Board>,   nullptr,                          'X', 'O' },                      // RENAME board, AI
};

// ============================================================
// Look: every color is defined here, change the numbers to restyle the window
// ============================================================
const COLORREF BG_COLOR     = RGB(255, 245, 248);   // window background (very light blush)
const COLORREF X_FILL       = RGB(248, 187, 208);   // cell holding an X (pastel pink)
const COLORREF O_FILL       = RGB(190, 230, 200);   // cell holding an O (pastel green)
const COLORREF EMPTY_FILL   = RGB(255, 253, 252);   // empty cell
const COLORREF OFF_FILL     = RGB(226, 214, 220);   // cell that is not playable (#), dusty rose-grey
const COLORREF OTHER_FILL   = RGB(255, 226, 214);   // any other symbol (letters, numbers), pale peach
const COLORREF BUTTON_FILL  = RGB(168, 218, 181);   // New game button (pastel green)
const COLORREF X_TEXT       = RGB(194, 24, 91);     // status text when it is X's turn (deep pink)
const COLORREF O_TEXT       = RGB(46, 125, 50);     // status text when it is O's turn (deep green)
const COLORREF X_INK        = RGB(136, 14, 79);     // letter color on a pink X cell
const COLORREF O_INK        = RGB(27, 94, 32);      // letter color on a green O cell
const COLORREF DARK_INK     = RGB(74, 40, 60);      // all other text (dark plum)

// ============================================================
// GUI state
// ============================================================
constexpr int CELL = 72;          // button size in pixels
constexpr int STEP = 76;          // distance between two buttons
constexpr int BOARD_TOP = 120;    // y position where the grid starts
constexpr int ID_START = 1;
constexpr int ID_GAME_BOX = 10;
constexpr int ID_MODE_BOX = 11;
constexpr int ID_CHOICE_BOX = 12;
constexpr int ID_CELL_BASE = 100;

std::unique_ptr<bgf::GameEngine<char>> g_game;
std::vector<HWND> g_cells;
std::vector<char> g_labels;       // what each cell currently shows (copied from the board)
int g_rows = 0;
int g_cols = 0;
int g_gameIndex = 0;              // which entry of g_games is being played
int g_fromRow = -1;               // SLIDE games: the token picked by the first click
int g_fromCol = -1;
HWND g_gameBox, g_modeBox, g_choiceBox, g_statusText, g_hintText;
HFONT g_bigFont, g_smallFont, g_statusFont, g_hintFont;
HBRUSH g_bgBrush;

// Make a color a bit lighter (positive) or darker (negative)
COLORREF Shade(COLORREF c, int amount) {
    auto fix = [&](int v) { return std::max(0, std::min(255, v + amount)); };
    return RGB(fix(GetRValue(c)), fix(GetGValue(c)), fix(GetBValue(c)));
}

// The short instruction shown under the status line
const char* HintFor(InputMode m) {
    switch (m) {
    case InputMode::LETTER: return "Pick a letter in the box, then click a cell";
    case InputMode::NUMBER: return "Pick a number in the box (odd for the first player, even for the second), then click a cell";
    case InputMode::COLUMN: return "Click any cell in a column to drop your mark";
    case InputMode::SLIDE:  return "Click one of your tokens, then the empty cell next to it";
    default:                return "Click a cell to play";
    }
}

void RedrawCells() {
    for (HWND b : g_cells) InvalidateRect(b, nullptr, FALSE);   // ask Windows to repaint each cell
}

// Paint one owner-drawn button: either a board cell or the "New game" button
void DrawButton(const DRAWITEMSTRUCT* d) {
    HDC dc = d->hDC;
    RECT rc = d->rcItem;
    bool pressed = (d->itemState & ODS_SELECTED) != 0;

    COLORREF fill = EMPTY_FILL;
    COLORREF ink = DARK_INK;
    HFONT font = g_bigFont;
    const char* text = "";
    char buf[2] = { 0, 0 };

    if (d->CtlID == ID_START) {
        fill = BUTTON_FILL;
        ink = O_INK;
        font = g_smallFont;
        text = "New game";
    }
    else {
        int idx = (int)d->CtlID - ID_CELL_BASE;
        char label = (idx >= 0 && idx < (int)g_labels.size()) ? g_labels[idx] : ' ';

        if (label == 'X')      { fill = X_FILL; ink = X_INK; }
        else if (label == 'O') { fill = O_FILL; ink = O_INK; }
        else if (label == '#') { fill = OFF_FILL; }
        else if (label != ' ' && label != '\0') { fill = OTHER_FILL; }

        if (label != ' ' && label != '#' && label != '\0') {
            buf[0] = label;
            text = buf;
        }

        // the token picked by the first click of a SLIDE move is shown darker
        if (g_fromRow >= 0 && idx == g_fromRow * g_cols + g_fromCol) fill = Shade(fill, -45);
    }
    if (pressed) fill = Shade(fill, -25);

    // 1. paint the background color behind the rounded corners
    HBRUSH bg = CreateSolidBrush(BG_COLOR);
    FillRect(dc, &rc, bg);
    DeleteObject(bg);

    // 2. paint the rounded rectangle
    HBRUSH br = CreateSolidBrush(fill);
    HGDIOBJ oldBrush = SelectObject(dc, br);
    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, 18, 18);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(br);

    // 3. paint the text in the middle
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, ink);
    DrawTextA(dc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont);
}

// Destroy the old buttons and create one button per board cell
void BuildGrid(HWND hwnd, int rows, int cols) {
    for (HWND h : g_cells) DestroyWindow(h);
    g_cells.clear();
    g_rows = rows;
    g_cols = cols;
    g_labels.assign(rows * cols, ' ');

    // Center the grid horizontally
    RECT client;
    GetClientRect(hwnd, &client);
    int boardWidth = cols * STEP - (STEP - CELL);
    int left = (client.right - boardWidth) / 2;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int id = ID_CELL_BASE + r * cols + c;
            HWND b = CreateWindowA("BUTTON", "", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                left + c * STEP, BOARD_TOP + r * STEP, CELL, CELL,
                hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
            g_cells.push_back(b);
        }
    }
}

// Show or fill the little drop-down box that games with LETTER / NUMBER input need
void RefreshChoice() {
    const GameDef& def = g_games[g_gameIndex];

    if (def.mode != InputMode::LETTER && def.mode != InputMode::NUMBER) {
        ShowWindow(g_choiceBox, SW_HIDE);
        return;
    }
    ShowWindow(g_choiceBox, SW_SHOW);

    if (def.mode == InputMode::LETTER) {
        if (SendMessageA(g_choiceBox, CB_GETCOUNT, 0, 0) == 0) {          // fill A-Z once per game
            for (char c = 'A'; c <= 'Z'; ++c) {
                char t[2] = { c, 0 };
                SendMessageA(g_choiceBox, CB_ADDSTRING, 0, (LPARAM)t);
            }
            SendMessageA(g_choiceBox, CB_SETCURSEL, 0, 0);
        }
    }
    else {
        // NUMBER: refill every turn with the numbers the current player may still use
        SendMessageA(g_choiceBox, CB_RESETCONTENT, 0, 0);
        bool firstPlayer = (g_game->get_current_player().get_symbol() == def.sym1);
        for (char c = '1'; c <= '9'; ++c) {
            bool odd = ((c - '0') % 2 == 1);
            if (odd != firstPlayer) continue;                              // first player: odd, second: even
            if (std::find(g_labels.begin(), g_labels.end(), c) != g_labels.end()) continue;   // already on the board
            char t[2] = { c, 0 };
            SendMessageA(g_choiceBox, CB_ADDSTRING, 0, (LPARAM)t);
        }
        SendMessageA(g_choiceBox, CB_SETCURSEL, 0, 0);
    }
}

// The letter or number currently picked in the drop-down (0 if nothing)
char GetChoice() {
    int i = (int)SendMessageA(g_choiceBox, CB_GETCURSEL, 0, 0);
    if (i < 0) return 0;
    char buf[8] = {};
    SendMessageA(g_choiceBox, CB_GETLBTEXT, i, (LPARAM)buf);
    return buf[0];
}

// Copy the board's display matrix into g_labels, repaint, and update the text lines
void UpdateScreen(HWND hwnd) {
    const auto matrix = g_game->get_board().get_display_matrix();
    bool over = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < g_rows; ++r)
        for (int c = 0; c < g_cols; ++c)
            g_labels[r * g_cols + c] = matrix[r][c];

    RedrawCells();
    RefreshChoice();

    if (over) {
        std::string msg = g_game->get_status_message();
        SetWindowTextA(g_statusText, msg.c_str());
        SetWindowTextA(g_hintText, "");
        InvalidateRect(g_statusText, nullptr, TRUE);
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    }
    else {
        const bgf::Player<char>& p = g_game->get_current_player();
        std::string turn = "Turn: " + p.get_name() + " (" + std::string(1, p.get_symbol()) + ")";
        SetWindowTextA(g_statusText, turn.c_str());
        SetWindowTextA(g_hintText, HintFor(g_games[g_gameIndex].mode));
        InvalidateRect(g_statusText, nullptr, TRUE);
    }
}

// Read the two drop-down lists and start a fresh game
void StartGame(HWND hwnd) {
    int gi = (int)SendMessageA(g_gameBox, CB_GETCURSEL, 0, 0);
    int mode = (int)SendMessageA(g_modeBox, CB_GETCURSEL, 0, 0);
    if (gi < 0 || gi >= (int)g_games.size()) return;
    g_gameIndex = gi;
    g_fromRow = g_fromCol = -1;
    SendMessageA(g_choiceBox, CB_RESETCONTENT, 0, 0);
    const GameDef& def = g_games[gi];

    auto board = def.makeBoard();

    std::string n1 = std::string("Player ") + def.sym1;
    std::string n2 = std::string("Player ") + def.sym2;

    std::shared_ptr<bgf::Player<char>> p1 =
        std::make_shared<bgf::Player<char>>(n1, def.sym1, bgf::PlayerType::HUMAN);
    std::shared_ptr<bgf::Player<char>> p2;

    if (mode == 1) {                                   // Human vs Random
        p2 = std::make_shared<bgf::RandomPlayer<char>>(n2, def.sym2);
    }
    else if (mode == 2) {                              // Human vs Smart AI
        if (def.makeAI) p2 = def.makeAI("Smart AI", def.sym2);
        else            p2 = std::make_shared<bgf::RandomPlayer<char>>(n2, def.sym2);   // this game has no AI
    }
    else {                                             // Human vs Human
        p2 = std::make_shared<bgf::Player<char>>(n2, def.sym2, bgf::PlayerType::HUMAN);
    }

    BuildGrid(hwnd, board->get_rows(), board->get_columns());

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players{ p1, p2 };
    // nullptr for the UI: the window does the drawing, not a ConsoleUI
    g_game = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
    UpdateScreen(hwnd);
}

// A board cell was clicked: turn the click into a Move, depending on the game's input mode
void OnCellClick(HWND hwnd, int index) {
    if (!g_game) return;
    if (g_game->get_status() != bgf::GameStatus::IN_PROGRESS) return;

    const GameDef& def = g_games[g_gameIndex];
    const bgf::Player<char>& current = g_game->get_current_player();
    if (current.get_type() != bgf::PlayerType::HUMAN) return;

    char sym = current.get_symbol();
    int row = index / g_cols;
    int col = index % g_cols;
    std::optional<bgf::Move<char>> move;

    switch (def.mode) {
    case InputMode::CELL:
        move = bgf::Move<char>(row, col, sym);
        break;

    case InputMode::LETTER:
    case InputMode::NUMBER: {
        char ch = GetChoice();                      // the move's symbol is what was picked in the box
        if (ch == 0) { SetWindowTextA(g_hintText, "Pick something in the box first"); return; }
        move = bgf::Move<char>(row, col, ch);
        break;
    }

    case InputMode::COLUMN: {
        // the mark falls to the lowest empty cell of the clicked column (last row = bottom)
        int target = -1;
        for (int r = g_rows - 1; r >= 0; --r) {
            if (g_labels[r * g_cols + col] == ' ') { target = r; break; }
        }
        if (target < 0) { SetWindowTextA(g_hintText, "That column is full"); return; }
        move = bgf::Move<char>(target, col, sym);
        break;
    }

    case InputMode::SLIDE: {
        char cell = g_labels[index];
        if (g_fromRow < 0) {                        // first click: choose one of my tokens
            if (cell == sym) {
                g_fromRow = row; g_fromCol = col;
                RedrawCells();
                SetWindowTextA(g_hintText, "Now click the empty cell next to it");
            }
            else {
                SetWindowTextA(g_hintText, "Click one of your own tokens first");
            }
            return;
        }
        if (row == g_fromRow && col == g_fromCol) { // clicked the same token again: cancel
            g_fromRow = g_fromCol = -1;
            RedrawCells();
            SetWindowTextA(g_hintText, HintFor(def.mode));
            return;
        }
        if (cell == sym) {                          // clicked another of my tokens: switch to it
            g_fromRow = row; g_fromCol = col;
            RedrawCells();
            return;
        }
        move = bgf::Move<char>(row, col, sym, g_fromRow, g_fromCol);   // destination, symbol, origin
        break;
    }
    }

    if (!move) return;
    g_fromRow = g_fromCol = -1;

    if (!g_game->submit_move(*move)) {
        RedrawCells();
        SetWindowTextA(g_hintText, "Invalid move, try again");
        return;
    }

    // Let the Random / AI player answer (it may be several turns in a row)
    while (g_game->get_status() == bgf::GameStatus::IN_PROGRESS &&
        g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if (!g_game->step_ai()) break;
    }
    UpdateScreen(hwnd);
}

// ============================================================
// Window procedure: handles creation, drawing, clicks and closing
// ============================================================
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_bigFont = CreateFontA(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_smallFont = CreateFontA(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_statusFont = CreateFontA(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_hintFont = CreateFontA(17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        RECT client;
        GetClientRect(hwnd, &client);

        // Drop-down with all registered games
        g_gameBox = CreateWindowA("COMBOBOX", "", CBS_DROPDOWNLIST | WS_CHILD | WS_VISIBLE | WS_VSCROLL,
            20, 15, 200, 300, hwnd, (HMENU)(INT_PTR)ID_GAME_BOX, nullptr, nullptr);
        for (const auto& g : g_games)
            SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)g.name.c_str());
        SendMessageA(g_gameBox, CB_SETCURSEL, 0, 0);

        // Drop-down with the player modes
        g_modeBox = CreateWindowA("COMBOBOX", "", CBS_DROPDOWNLIST | WS_CHILD | WS_VISIBLE,
            228, 15, 150, 120, hwnd, (HMENU)(INT_PTR)ID_MODE_BOX, nullptr, nullptr);
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Human");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Random");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Smart AI");
        SendMessageA(g_modeBox, CB_SETCURSEL, 0, 0);

        // Owner-drawn "New game" button (painted by DrawButton)
        CreateWindowA("BUTTON", "", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
            386, 13, 110, 30, hwnd, (HMENU)(INT_PTR)ID_START, nullptr, nullptr);

        // Letter / number picker, only visible for the games that need it
        g_choiceBox = CreateWindowA("COMBOBOX", "", CBS_DROPDOWNLIST | WS_CHILD | WS_VSCROLL,
            504, 15, 70, 300, hwnd, (HMENU)(INT_PTR)ID_CHOICE_BOX, nullptr, nullptr);

        g_statusText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 55, client.right - 40, 34, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_statusFont, TRUE);

        g_hintText = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 88, client.right - 40, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_hintText, WM_SETFONT, (WPARAM)g_hintFont, TRUE);

        StartGame(hwnd);   // show a board right away
        return 0;
    }

    if (msg == WM_DRAWITEM) {
        DrawButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;
    }

    // Static text (status and hint): blush background, status color follows whose turn it is
    if (msg == WM_CTLCOLORSTATIC) {
        HDC dc = (HDC)wParam;
        COLORREF ink = DARK_INK;
        if ((HWND)lParam == g_statusText && g_game &&
            g_game->get_status() == bgf::GameStatus::IN_PROGRESS) {
            char s = g_game->get_current_player().get_symbol();
            if (s == 'X') ink = X_TEXT;
            else if (s == 'O') ink = O_TEXT;
        }
        SetTextColor(dc, ink);
        SetBkColor(dc, BG_COLOR);
        return (LRESULT)g_bgBrush;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id == ID_START) {
            StartGame(hwnd);
        }
        else if (id >= ID_CELL_BASE && id < ID_CELL_BASE + g_rows * g_cols) {
            OnCellClick(hwnd, id - ID_CELL_BASE);   // turn the button id back into a cell index
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    g_bgBrush = CreateSolidBrush(BG_COLOR);

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "BoardGamesWindow";
    wc.hbrBackground = g_bgBrush;
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("BoardGamesWindow", "Board Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 620, 740,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}