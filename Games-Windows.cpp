#define NOMINMAX
#include <windows.h>
#include <memory>
#include <string>

// Unchanged framework and game files
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "MisereGame.h"
#include "DiamondGame.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"
#include "MyGame.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"

// Game numbers (same order as the console menu)
const int GAME_XO = 0;
const int GAME_SUS = 1;
const int GAME_FOUR_IN_ROW = 2;
const int GAME_FIVE_BY_FIVE = 3;
const int GAME_WORD = 4;
const int GAME_MISERE = 5;
const int GAME_DIAMOND = 6;
const int GAME_FOUR_BY_FOUR = 7;
const int GAME_PYRAMID = 8;
const int GAME_NUMERICAL = 9;
const int GAME_INFINITY = 10;
const int GAME_MEMORY = 11;

const char* GAME_NAMES[12] = {
    "Classic X-O (3x3)", "SUS", "Four-in-a-row", "5x5 Tic-Tac-Toe",
    "Word Tic-Tac-Toe", "Misere Tic-Tac-Toe", "Diamond Tic-Tac-Toe", "4x4 Tic-Tac-Toe",
    "Pyramid Tic-Tac-Toe", "Numerical Tic-Tac-Toe", "Infinity Tic-Tac-Toe", "Memory Tic-Tac-Toe"
};

// The biggest boards are Diamond (7 x 7) and Four-in-a-row (6 x 7)
const int MAX_ROWS = 7;
const int MAX_COLS = 7;
const int CELL_SIZE = 62;
const int GRID_TOP = 175;

// Button IDs
const int ID_START = 1;
const int ID_CELL = 100;   // cells are 100 + row * MAX_COLS + col
const int TIMER_AI = 1;

// UI Handles
HWND g_cells[MAX_ROWS][MAX_COLS];
HWND g_statusText;
HWND g_gameBox;
HWND g_type1Box;
HWND g_type2Box;
HWND g_extraLabel;
HWND g_extraBox;
HFONT g_bigFont;

int g_gameId = GAME_XO;
std::unique_ptr<bgf::GameEngine<char>> g_game;    // every game except Numerical
std::unique_ptr<bgf::GameEngine<int>> g_numGame;  // Numerical uses int symbols
bool g_gameOverShown = false;

// 4x4: the first click picks the token, the second click picks where it goes
int g_fromRow = -1;
int g_fromCol = -1;

bool HasGame() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame != nullptr;
    }
    return g_game != nullptr;
}

bool IsOver() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_status() != bgf::GameStatus::IN_PROGRESS;
    }
    return g_game->get_status() != bgf::GameStatus::IN_PROGRESS;
}

std::string StatusMessage() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_status_message();
    }
    return g_game->get_status_message();
}

std::string CurrentName() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_current_player().get_name();
    }
    return g_game->get_current_player().get_name();
}

bool CurrentIsHuman() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
    return g_game->get_current_player().get_type() == bgf::PlayerType::HUMAN;
}

int BoardRows() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_board().get_rows();
    }
    return g_game->get_board().get_rows();
}

int BoardColumns() {
    if (g_gameId == GAME_NUMERICAL) {
        return g_numGame->get_board().get_columns();
    }
    return g_game->get_board().get_columns();
}

// What each cell shows. At the end of the game the real board is shown (Memory hides it while playing)
char CellText(int r, int c) {
    if (g_gameId == GAME_NUMERICAL) {
        int value = g_numGame->get_board().get_board_matrix()[r][c];
        if (value == 0) {
            return ' ';
        }
        return (char)('0' + value);
    }
    if (IsOver()) {
        return g_game->get_board().get_board_matrix()[r][c];
    }
    return g_game->get_board().get_display_matrix()[r][c];
}

// Update the board buttons and the status label from the framework's board
void UpdateScreen(HWND hwnd) {
    if (!HasGame()) {
        return;
    }

    int rows = BoardRows();
    int cols = BoardColumns();

    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            if (r >= rows || c >= cols) {
                ShowWindow(g_cells[r][c], SW_HIDE);
                continue;
            }

            char ch = CellText(r, c);

            // Pyramid and Diamond: '#' cells are not part of the board
            if ((g_gameId == GAME_PYRAMID || g_gameId == GAME_DIAMOND) && ch == '#') {
                ShowWindow(g_cells[r][c], SW_HIDE);
                continue;
            }

            char label[2] = { ch, '\0' };
            SetWindowTextA(g_cells[r][c], label);
            ShowWindow(g_cells[r][c], SW_SHOW);
        }
    }

    if (IsOver()) {
        std::string msg = StatusMessage();
        SetWindowTextA(g_statusText, msg.c_str());
        if (!g_gameOverShown) {
            g_gameOverShown = true;
            KillTimer(hwnd, TIMER_AI);
            MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
        }
    }
    else {
        std::string turn = "Turn: " + CurrentName();
        if (g_gameId == GAME_FOUR_BY_FOUR && g_fromRow != -1) {
            turn += "  (now click where to move it)";
        }
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

char PlayerSymbol(int slot) {
    if (g_gameId == GAME_SUS) {
        return slot == 0 ? 'S' : 'U';
    }
    if (g_gameId == GAME_WORD) {
        return slot == 0 ? '1' : '2';
    }
    return slot == 0 ? 'X' : 'O';
}

// type: 0 = Human, 1 = Random, 2 = Smart AI
// Returns nullptr when this game has no Smart AI yet
std::shared_ptr<bgf::Player<char>> MakePlayer(int slot, int type) {
    char symbol = PlayerSymbol(slot);
    std::string name = "Player " + std::to_string(slot + 1) + " (" + std::string(1, symbol) + ")";

    if (type == 0) {
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
    if (type == 1) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    // Smart AI
    if (g_gameId == GAME_XO) return std::make_shared<XOMinimaxPlayer>(name, symbol);
    if (g_gameId == GAME_FIVE_BY_FIVE) return std::make_shared<FiveByFiveAIPlayer>(name, symbol);
    if (g_gameId == GAME_WORD) return std::make_shared<WordAIPlayer>(name, symbol);
    if (g_gameId == GAME_MISERE) return std::make_shared<MisereMinimaxPlayer>(name, symbol);
    if (g_gameId == GAME_DIAMOND) return std::make_shared<DiamondAIPlayer>(name, symbol);
    if (g_gameId == GAME_FOUR_BY_FOUR) return std::make_shared<FourByFourXOMinimaxPlayer>(name, symbol);
    if (g_gameId == GAME_PYRAMID) return std::make_shared<PyramidXOMinimaxPlayer>(name, symbol);
    // group games: no Smart AI needed, so AI plays random (same as the console)
    if (g_gameId == GAME_INFINITY || g_gameId == GAME_MEMORY) return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    // SUS and Four-in-a-row: Smart AI not added yet (add it here)

    return nullptr;
}

std::shared_ptr<bgf::Board<char>> MakeBoard() {
    if (g_gameId == GAME_XO) return std::make_shared<XOBoard>();
    if (g_gameId == GAME_SUS) return std::make_shared<SUSBoard>();
    if (g_gameId == GAME_FOUR_IN_ROW) return std::make_shared<FourInRowBoard>();
    if (g_gameId == GAME_FIVE_BY_FIVE) return std::make_shared<FiveByFiveBoard>();
    if (g_gameId == GAME_WORD) return std::make_shared<WordBoard>();
    if (g_gameId == GAME_MISERE) return std::make_shared<MisereBoard>();
    if (g_gameId == GAME_DIAMOND) return std::make_shared<DiamondBoard>();
    if (g_gameId == GAME_FOUR_BY_FOUR) return std::make_shared<FourByFourXOBoard>();
    if (g_gameId == GAME_PYRAMID) return std::make_shared<PyramidXOBoard>();
    if (g_gameId == GAME_INFINITY) return std::make_shared<InfinityBoard>();
    return std::make_shared<MemoryBoard>();
}

// Numerical needs a number to place, Word needs a letter
void SetupExtraBox() {
    SendMessageA(g_extraBox, CB_RESETCONTENT, 0, 0);

    if (g_gameId == GAME_NUMERICAL) {
        SetWindowTextA(g_extraLabel, "Number:");
        for (int i = 1; i <= 9; ++i) {
            std::string item = std::to_string(i);
            SendMessageA(g_extraBox, CB_ADDSTRING, 0, (LPARAM)item.c_str());
        }
    }
    else if (g_gameId == GAME_WORD) {
        SetWindowTextA(g_extraLabel, "Letter:");
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            char item[2] = { ch, '\0' };
            SendMessageA(g_extraBox, CB_ADDSTRING, 0, (LPARAM)item);
        }
    }

    bool needed = (g_gameId == GAME_NUMERICAL || g_gameId == GAME_WORD);
    SendMessageA(g_extraBox, CB_SETCURSEL, 0, 0);
    ShowWindow(g_extraLabel, needed ? SW_SHOW : SW_HIDE);
    ShowWindow(g_extraBox, needed ? SW_SHOW : SW_HIDE);
}

// Start the game picked in the boxes
void StartGame(HWND hwnd) {
    KillTimer(hwnd, TIMER_AI);
    int newGame = (int)SendMessageA(g_gameBox, CB_GETCURSEL, 0, 0);
    int type1 = (int)SendMessageA(g_type1Box, CB_GETCURSEL, 0, 0);
    int type2 = (int)SendMessageA(g_type2Box, CB_GETCURSEL, 0, 0);

    g_gameId = newGame;
    g_game.reset();
    g_numGame.reset();
    g_fromRow = -1;
    g_fromCol = -1;
    g_gameOverShown = false;
    SetupExtraBox();

    if (g_gameId == GAME_NUMERICAL) {
        // group game: no Smart AI needed, so AI plays random (same as the console)
        std::shared_ptr<bgf::Player<int>> p1;
        std::shared_ptr<bgf::Player<int>> p2;
        if (type1 == 0) p1 = std::make_shared<bgf::Player<int>>("Player 1 (odd)", 1, bgf::PlayerType::HUMAN);
        else p1 = std::make_shared<bgf::RandomPlayer<int>>("Player 1 (odd)", 1);
        if (type2 == 0) p2 = std::make_shared<bgf::Player<int>>("Player 2 (even)", 2, bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<int>>("Player 2 (even)", 2);

        // Pass nullptr for UI because Windows handles the screen
        g_numGame = std::make_unique<bgf::GameEngine<int>>(std::make_shared<NumericalBoard>(), std::array{ p1, p2 }, nullptr);
    }
    else {
        std::shared_ptr<bgf::Player<char>> p1 = MakePlayer(0, type1);
        std::shared_ptr<bgf::Player<char>> p2 = MakePlayer(1, type2);
        if (!p1 || !p2) {
            MessageBoxA(hwnd, "Smart AI is not added for this game yet.", "Not available", MB_OK);
            return;
        }

        g_game = std::make_unique<bgf::GameEngine<char>>(MakeBoard(), std::array{ p1, p2 }, nullptr);
    }

    UpdateScreen(hwnd);
    SetTimer(hwnd, TIMER_AI, 400, nullptr); // lets Random / AI players move
}

// A human clicked a board cell
void CellClicked(HWND hwnd, int row, int col) {
    if (!HasGame() || IsOver() || !CurrentIsHuman()) {
        return;
    }

    bool done = false;

    if (g_gameId == GAME_NUMERICAL) {
        int value = (int)SendMessageA(g_extraBox, CB_GETCURSEL, 0, 0) + 1;
        done = g_numGame->submit_move(bgf::Move<int>(row, col, value));
    }
    else {
        char sym = g_game->get_current_player().get_symbol();

        if (g_gameId == GAME_WORD) {
            char letter = (char)('A' + SendMessageA(g_extraBox, CB_GETCURSEL, 0, 0));
            done = g_game->submit_move(bgf::Move<char>(row, col, letter));
        }
        else if (g_gameId == GAME_FOUR_IN_ROW) {
            // the mark goes to the lowest empty cell of the clicked column
            int drop = -1;
            for (int r = BoardRows() - 1; r >= 0; --r) {
                if (g_game->get_board().get_cell(r, col) == ' ') {
                    drop = r;
                    break;
                }
            }
            if (drop != -1) {
                done = g_game->submit_move(bgf::Move<char>(drop, col, sym));
            }
        }
        else if (g_gameId == GAME_FOUR_BY_FOUR) {
            if (g_fromRow == -1) {
                // first click: pick one of your own tokens
                if (g_game->get_board().get_cell(row, col) == sym) {
                    g_fromRow = row;
                    g_fromCol = col;
                }
            }
            else {
                // second click: where to move it
                done = g_game->submit_move(bgf::Move<char>(row, col, sym, g_fromRow, g_fromCol));
                g_fromRow = -1;
                g_fromCol = -1;
            }
        }
        else {
            done = g_game->submit_move(bgf::Move<char>(row, col, sym));
        }
    }

    UpdateScreen(hwnd);
    if (done) {
        SetTimer(hwnd, TIMER_AI, 400, nullptr);
    }
}

// Random / AI turn, one move every 400 ms so you can watch it
void AITurn(HWND hwnd) {
    if (!HasGame() || IsOver() || CurrentIsHuman()) {
        KillTimer(hwnd, TIMER_AI);
        return;
    }

    bool moved;
    if (g_gameId == GAME_NUMERICAL) {
        moved = g_numGame->step_ai();
    }
    else {
        moved = g_game->step_ai();
    }

    if (!moved) {
        KillTimer(hwnd, TIMER_AI);
    }
    UpdateScreen(hwnd);
}

HWND MakeCombo(HWND hwnd, int x, int y, int width) {
    return CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST,
        x, y, width, 300, hwnd, nullptr, nullptr, nullptr);
}

void AddPlayerTypes(HWND box) {
    SendMessageA(box, CB_ADDSTRING, 0, (LPARAM)"Human");
    SendMessageA(box, CB_ADDSTRING, 0, (LPARAM)"Random Computer");
    SendMessageA(box, CB_ADDSTRING, 0, (LPARAM)"Smart AI");
    SendMessageA(box, CB_SETCURSEL, 0, 0);
}

// Handles all window events (creation, button clicks, timer, closing)
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        // Menu: game, player types and start button
        CreateWindowA("STATIC", "Game:", WS_VISIBLE | WS_CHILD, 20, 18, 70, 20, hwnd, nullptr, nullptr, nullptr);
        g_gameBox = MakeCombo(hwnd, 95, 15, 250);
        for (int i = 0; i < 12; ++i) {
            SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)GAME_NAMES[i]);
        }
        SendMessageA(g_gameBox, CB_SETCURSEL, 0, 0);

        CreateWindowA("BUTTON", "Start Game", WS_VISIBLE | WS_CHILD,
            360, 12, 150, 30, hwnd, (HMENU)ID_START, nullptr, nullptr);

        CreateWindowA("STATIC", "Player 1:", WS_VISIBLE | WS_CHILD, 20, 58, 70, 20, hwnd, nullptr, nullptr, nullptr);
        g_type1Box = MakeCombo(hwnd, 95, 55, 160);
        AddPlayerTypes(g_type1Box);

        CreateWindowA("STATIC", "Player 2:", WS_VISIBLE | WS_CHILD, 270, 58, 70, 20, hwnd, nullptr, nullptr, nullptr);
        g_type2Box = MakeCombo(hwnd, 345, 55, 160);
        AddPlayerTypes(g_type2Box);

        // Number (Numerical) or letter (Word) to place
        g_extraLabel = CreateWindowA("STATIC", "", WS_CHILD, 20, 98, 70, 20, hwnd, nullptr, nullptr, nullptr);
        g_extraBox = MakeCombo(hwnd, 95, 95, 80);

        // Status label
        g_statusText = CreateWindowA("STATIC", "Pick a game and press Start Game", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 135, 490, 25, hwnd, nullptr, nullptr, nullptr);

        g_bigFont = CreateFontA(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // Board buttons, hidden until a game starts
        for (int r = 0; r < MAX_ROWS; ++r) {
            for (int c = 0; c < MAX_COLS; ++c) {
                int id = ID_CELL + r * MAX_COLS + c;
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_CHILD,
                    20 + c * (CELL_SIZE + 2), GRID_TOP + r * (CELL_SIZE + 2), CELL_SIZE, CELL_SIZE,
                    hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_bigFont, TRUE);
            }
        }
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id == ID_START) {
            StartGame(hwnd);
        }

        // Clicked one of the board buttons
        if (id >= ID_CELL && id < ID_CELL + MAX_ROWS * MAX_COLS) {
            int row = (id - ID_CELL) / MAX_COLS;
            int col = (id - ID_CELL) % MAX_COLS;
            CellClicked(hwnd, row, col);
        }
        return 0;
    }

    if (msg == WM_TIMER) {
        AITurn(hwnd);
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "GamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("GamesWindow", "FCAI Board Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 555, 700,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
