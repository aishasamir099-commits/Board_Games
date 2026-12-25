#define NOMINMAX
#include <windows.h>
#include <memory>
#include <string>
#include <array>
#include <vector>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Game9.h"
#include "Memory_XO_Game.h"
#include "Misere_Game.h"
#include "6Diamond_Game.h"
#include "Pyramid_Game8.h"
#include "FourByFour_Game7.h"
#include "SUS_Game.h"
#include "Four_IAR.h"
#include "Infinity_Game11.h"
#include "FiveByFiveXO_Game3.h"
#include "WordMatching_Game4.h"

// ==================== Theme ====================
const COLORREF BG     = RGB(24, 26, 38);
const COLORREF PANEL  = RGB(42, 46, 66);
const COLORREF TEXT   = RGB(236, 238, 245);
const COLORREF ACCENT = RGB(99, 102, 241);
const COLORREF CORAL  = RGB(251, 113, 133);
const COLORREF TEAL   = RGB(45, 212, 191);
const COLORREF MUTED  = RGB(100, 106, 128);

const char* GAME_NAMES[] = {
    "XO", "Numerical", "Memory XO", "4x4", "Pyramid",
    "Misere", "Diamond", "SUS", "Four IAR", "Infinity",
    "5x5", "Word", "Exit"
};

// ==================== State ====================
struct Item { HWND hwnd; int x, y, w, h; };
std::vector<Item> g_items;
int g_blockHeight = 0;

std::unique_ptr<bgf::GameEngine<char>> g_charGame;
std::unique_ptr<bgf::GameEngine<int>>  g_intGame;

HWND g_cells[6][7];
HWND g_numbers[10];
HWND g_letters[26];
HWND g_status;
HFONT g_titleFont, g_bigFont, g_uiFont;
HBRUSH g_bgBrush;

int g_game = 0, g_p1Type = 1, g_p2Type = 1;
int g_rows = 3, g_cols = 3;
int g_picked = 0;
int g_letterPicked = 0;
bool g_inGame = false;
int g_selRow = -1, g_selCol = -1;

// ==================== Helpers ====================
bool HasAI(int game) { return game != 2 && game != 3 && game != 10; }

HWND Add(HWND parent, const char* cls, const std::string& text, DWORD style,
         int id, int x, int y, int w, int h, HFONT font) {
    HWND c = CreateWindowA(cls, text.c_str(), WS_CHILD | WS_VISIBLE | style,
                           0, 0, w, h, parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
    SendMessageA(c, WM_SETFONT, (WPARAM)font, TRUE);
    g_items.push_back({ c, x, y, w, h });
    return c;
}

HWND Button(HWND p, const std::string& t, int id, int x, int y, int w, int h, HFONT f = nullptr) {
    return Add(p, "BUTTON", t, BS_OWNERDRAW, id, x, y, w, h, f ? f : g_uiFont);
}

HWND Label(HWND p, const std::string& t, int x, int y, int w, int h, HFONT f = nullptr) {
    return Add(p, "STATIC", t, SS_CENTER, 0, x, y, w, h, f ? f : g_uiFont);
}

void Layout(HWND hwnd) {
    RECT rc; GetClientRect(hwnd, &rc);
    int cx = rc.right / 2;
    int top = (rc.bottom - g_blockHeight) / 2;
    if (top < 10) top = 10;
    for (const Item& it : g_items)
        SetWindowPos(it.hwnd, nullptr, cx + it.x, top + it.y, it.w, it.h, SWP_NOZORDER);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void ClearScreen(HWND hwnd) {
    KillTimer(hwnd, 1);
    for (const Item& it : g_items) DestroyWindow(it.hwnd);
    g_items.clear();
    for (auto& row : g_cells) for (HWND& c : row) c = nullptr;
    for (HWND& n : g_numbers) n = nullptr;
    for (HWND& l : g_letters) l = nullptr;
    g_status = nullptr;
    g_inGame = false;
    g_picked = 0;
    g_letterPicked = 0;
    g_selRow = g_selCol = -1;
    g_charGame.reset();
    g_intGame.reset();
}

bool IsFirstPlayerTurn() {
    if (g_game == 2) return g_intGame->get_current_player().get_symbol() == 1;
    if (g_game == 8) return g_charGame->get_current_player().get_symbol() == 's';
    return g_charGame->get_current_player().get_symbol() == 'X';
}

bool IsHumanTurn() {
    return (IsFirstPlayerTurn() ? g_p1Type : g_p2Type) == 1;
}

// ==================== Screens ====================
void ShowMainMenu(HWND hwnd) {
    ClearScreen(hwnd);
    g_blockHeight = 630;
    Label(hwnd, "TicTacToe", -350, 0, 700, 64, g_titleFont);
    Label(hwnd, "Choose a game to play", -350, 72, 700, 30);
    for (int i = 0; i < 13; ++i) {
        int row = i / 4;
        int countInRow = (row == 3) ? 1 : 4;
        int shift = (4 - countInRow) * 89;
        Button(hwnd, GAME_NAMES[i], i + 1,
               -350 + shift + (i % 4) * 178, 130 + row * 126, 166, 112);
    }
    Layout(hwnd);
}

void ShowPlayerSelect(HWND hwnd, int game) {
    ClearScreen(hwnd);
    g_game = game;
    g_p1Type = g_p2Type = 1;
    g_blockHeight = 390;

    Label(hwnd, GAME_NAMES[game - 1], -300, 0, 600, 64, g_titleFont);
    const char* types[] = { "Human", "Random", "AI" };
    int count = HasAI(game) ? 3 : 2;
    int startX = -(count * 140 - 10) / 2;

    Label(hwnd, "Player 1", -200, 80, 400, 28);
    for (int i = 0; i < count; ++i) Button(hwnd, types[i], 200 + i, startX + i * 140, 112, 130, 44);
    Label(hwnd, "Player 2", -200, 176, 400, 28);
    for (int i = 0; i < count; ++i) Button(hwnd, types[i], 300 + i, startX + i * 140, 208, 130, 44);

    Button(hwnd, "Start Game", 400, -110, 284, 220, 52);
    Button(hwnd, "Back", 401, -110, 346, 220, 40);
    Layout(hwnd);
}

// ==================== Game Over popup ====================
void DrawButton(const DRAWITEMSTRUCT* dis);
std::string g_resultText;

void ClosePopup(HWND popup, int command) {
    HWND owner = GetWindow(popup, GW_OWNER);
    EnableWindow(owner, TRUE);
    DestroyWindow(popup);
    SetForegroundWindow(owner);
    if (command) PostMessageA(owner, WM_COMMAND, command, 0);
}

LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc; GetClientRect(hwnd, &rc);
        FillRect(dc, &rc, g_bgBrush);
        HBRUSH edge = CreateSolidBrush(ACCENT);
        FrameRect(dc, &rc, edge);
        RECT bar = { 0, 0, rc.right, 8 };
        FillRect(dc, &bar, edge);
        DeleteObject(edge);

        SetBkMode(dc, TRANSPARENT);
        HGDIOBJ old = SelectObject(dc, g_titleFont);
        SetTextColor(dc, TEXT);
        RECT title = { 20, 34, rc.right - 20, 90 };
        DrawTextA(dc, "Game Finished", -1, &title, DT_CENTER | DT_SINGLELINE);
        SelectObject(dc, g_uiFont);
        SetTextColor(dc, TEAL);
        RECT body = { 30, 108, rc.right - 30, 170 };
        DrawTextA(dc, g_resultText.c_str(), -1, &body, DT_CENTER | DT_WORDBREAK);
        SelectObject(dc, old);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DRAWITEM:
        DrawButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;
    case WM_COMMAND:
        ClosePopup(hwnd, LOWORD(wParam));
        return 0;
    case WM_CLOSE:
        ClosePopup(hwnd, 0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

void ShowGameOver(HWND owner, const std::string& message) {
    g_resultText = message;
    const int w = 420, h = 260;
    RECT rc; GetWindowRect(owner, &rc);
    HWND popup = CreateWindowA("GameOverPopup", "", WS_POPUP,
        (rc.left + rc.right - w) / 2, (rc.top + rc.bottom - h) / 2, w, h,
        owner, nullptr, nullptr, nullptr);
    SetWindowRgn(popup, CreateRoundRectRgn(0, 0, w + 1, h + 1, 24, 24), TRUE);

    const char* labels[] = { "Play Again", "Menu" };
    for (int i = 0; i < 2; ++i) {
        HWND b = CreateWindowA("BUTTON", labels[i], WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            40 + i * 180, 184, 160, 48, popup,
            (HMENU)(INT_PTR)(i == 0 ? 400 : 402), nullptr, nullptr);
        SendMessageA(b, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
    }
    EnableWindow(owner, FALSE);
    ShowWindow(popup, SW_SHOW);
}

// ==================== Board updates ====================
template <class Game>
void ShowResult(HWND hwnd, Game& game) {
    if (game->get_status() != bgf::GameStatus::IN_PROGRESS) {
        KillTimer(hwnd, 1);
        std::string msg = game->get_status_message();
        SetWindowTextA(g_status, msg.c_str());
        ShowGameOver(hwnd, msg);
    } else {
        std::string turn = "Turn: " + game->get_current_player().get_name();
        SetWindowTextA(g_status, turn.c_str());
    }
}

void UpdateCharScreen(HWND hwnd) {
    auto board = g_charGame->get_board().get_display_matrix();
    bool over = g_charGame->get_status() != bgf::GameStatus::IN_PROGRESS;
    bool shaped = (g_game == 5 || g_game == 7);

    for (int r = 0; r < g_rows; ++r)
        for (int c = 0; c < g_cols; ++c) {
            bool blocked = board[r][c] == '#';
            char text[2] = { blocked ? ' ' : board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], text);
            EnableWindow(g_cells[r][c], !over && !blocked);
            if (shaped && blocked) ShowWindow(g_cells[r][c], SW_HIDE);
            InvalidateRect(g_cells[r][c], nullptr, TRUE);
        }

    if (g_game == 12 && !over) {
        for (int i = 0; i < 26; ++i)
            if (g_letters[i]) EnableWindow(g_letters[i], IsHumanTurn());
    }

    ShowResult(hwnd, g_charGame);
}

void UpdateIntScreen(HWND hwnd) {
    auto board = g_intGame->get_board().get_display_matrix();
    bool over = g_intGame->get_status() != bgf::GameStatus::IN_PROGRESS;
    bool used[10] = {};

    for (int r = 0; r < g_rows; ++r)
        for (int c = 0; c < g_cols; ++c) {
            int v = board[r][c];
            if (v >= 1 && v <= 9) used[v] = true;
            std::string text = (v >= 1 && v <= 9) ? std::to_string(v) : " ";
            SetWindowTextA(g_cells[r][c], text.c_str());
            EnableWindow(g_cells[r][c], !over);
            InvalidateRect(g_cells[r][c], nullptr, TRUE);
        }

    int parity = IsFirstPlayerTurn() ? 1 : 0;
    for (int n = 1; n <= 9; ++n) {
        EnableWindow(g_numbers[n], !over && IsHumanTurn() && !used[n] && n % 2 == parity);
        InvalidateRect(g_numbers[n], nullptr, TRUE);
    }
    ShowResult(hwnd, g_intGame);
}

// ==================== Game setup ====================
std::shared_ptr<bgf::Player<char>> MakePlayer(int type, char s) {
    std::string name(1, s);
    if (type == 1) return std::make_shared<bgf::Player<char>>("Player " + name, s, bgf::PlayerType::HUMAN);
    if (type == 3) {
        std::string ai = "AI " + name;
        if (g_game == 1) return std::make_shared<XOMinimaxPlayer>(ai, s);
        if (g_game == 4) return std::make_shared<FourByFourAI>(ai, s);
        if (g_game == 5) return std::make_shared<PyramidAI>(ai, s);
        if (g_game == 6) return std::make_shared<MisereMinimaxPlayer>(ai, s);
        if (g_game == 7) return std::make_shared<DiamondMinimaxPlayer>(ai, s);
        if (g_game == 8) return std::make_shared<SUSAI>(ai, s);
        if (g_game == 9) return std::make_shared<FOURAI>(ai, s);
        if (g_game == 11) return std::make_shared<Game3AIPlayer>(ai, s);
        if (g_game == 12) return std::make_shared<Game4AIPlayer>(ai, s);
    }
    return std::make_shared<bgf::RandomPlayer<char>>("Random " + name, s);
}

std::shared_ptr<bgf::Player<int>> MakeNumberPlayer(int type, int n) {
    std::string num = std::to_string(n);
    if (type == 1) return std::make_shared<bgf::Player<int>>("Player " + num, n, bgf::PlayerType::HUMAN);
    return std::make_shared<bgf::RandomPlayer<int>>("Random " + num, n);
}

template <class BoardType>
void MakeCharGame() {
    char p1sym = (g_game == 8) ? 's' : 'X';
    char p2sym = (g_game == 8) ? 'u' : 'O';
    auto p1 = MakePlayer(g_p1Type, p1sym);
    auto p2 = MakePlayer(g_p2Type, p2sym);
    g_charGame = std::make_unique<bgf::GameEngine<char>>(
        std::make_shared<BoardType>(), std::array{ p1, p2 }, nullptr);
}

void StartGame(HWND hwnd) {
    ClearScreen(hwnd);
    g_inGame = true;
    g_rows = g_cols = 3;
    if (g_game == 4) g_rows = g_cols = 4;
    if (g_game == 5) g_cols = 5;
    if (g_game == 7) g_rows = g_cols = 5;
    if (g_game == 9) g_rows = 6, g_cols = 7;
    if (g_game == 11) g_rows = g_cols = 5;

    int cell = (g_rows == 3 && g_cols == 3) ? 110 : (g_rows == 6 ? 72 : 82);
    int step = cell + 8;
    int gridW = g_cols * step - 8;
    int gridH = g_rows * step - 8;

    Label(hwnd, GAME_NAMES[g_game - 1], -300, 0, 600, 60, g_titleFont);
    g_status = Label(hwnd, "", -300, 66, 600, 30);

    for (int r = 0; r < g_rows; ++r)
        for (int c = 0; c < g_cols; ++c)
            g_cells[r][c] = Button(hwnd, " ", 500 + r * g_cols + c,
                                   -gridW / 2 + c * step, 110 + r * step, cell, cell, g_bigFont);

    int y = 110 + gridH + 16;
    if (g_game == 2) {
        for (int n = 1; n <= 9; ++n)
            g_numbers[n] = Button(hwnd, std::to_string(n), 600 + n, -238 + (n - 1) * 54, y, 46, 46);
        y += 62;
    }
    if (g_game == 12) {
        for (int i = 0; i < 26; ++i) {
            char letter[2] = { (char)('A' + i), '\0' };
            g_letters[i] = Button(hwnd, letter, 700 + i, -351 + i * 27, y, 26, 30);
        }
        y += 40;
    }
    Button(hwnd, "Back to Menu", 402, -100, y, 200, 42);
    g_blockHeight = y + 42;
    Layout(hwnd);

    if (g_game == 2) {
        auto p1 = MakeNumberPlayer(g_p1Type, 1);
        auto p2 = MakeNumberPlayer(g_p2Type, 2);
        g_intGame = std::make_unique<bgf::GameEngine<int>>(
            std::make_shared<NumericalBoard>(), std::array{ p1, p2 }, nullptr);
        UpdateIntScreen(hwnd);
    } else {
        switch (g_game) {
            case 1: MakeCharGame<XOBoard>(); break;
            case 3: MakeCharGame<MemoryXOBoard>(); break;
            case 4: MakeCharGame<FourByFourBoard>(); break;
            case 5: MakeCharGame<PyramidBoard>(); break;
            case 6: MakeCharGame<MisereBoard>(); break;
            case 7: MakeCharGame<DiamondBoard>(); break;
            case 8: MakeCharGame<SUSBoard>(); break;
            case 9: MakeCharGame<FourIARBoard>(); break;
            case 10: MakeCharGame<InfinityBoard>(); break;
            case 11: MakeCharGame<Game3Board>(); break;
            case 12: MakeCharGame<Game4Board>(); break;
        }
        UpdateCharScreen(hwnd);
    }
    SetTimer(hwnd, 1, 500, nullptr);
}

// ==================== Drawing ====================
void DrawButton(const DRAWITEMSTRUCT* dis) {
    int id = (int)dis->CtlID;
    char text[64] = {};
    GetWindowTextA(dis->hwndItem, text, 64);
    bool disabled = (dis->itemState & ODS_DISABLED) != 0;
    COLORREF fill = PANEL, ink = TEXT;

    if (id >= 1 && id <= 12) fill = (id % 2) ? ACCENT : RGB(124, 58, 237);
    if (id == 400) fill = ACCENT;
    if (id == 200 + g_p1Type - 1 || id == 300 + g_p2Type - 1) fill = ACCENT;
    if (id >= 500 && id <= 541) {
        bool first = text[0] == 'X' || text[0] == 's'
                  || (g_game == 2 && (text[0] - '0') % 2 == 1);
        ink = first ? CORAL : TEAL;
        if (g_game == 12 && text[0] >= 'A' && text[0] <= 'Z') ink = TEXT;
    }
    if (id >= 601 && id <= 609) {
        if (id - 600 == g_picked) fill = ACCENT;
        if (disabled) ink = MUTED;
    }
    if (id >= 700 && id <= 725) {
        if (id - 699 == g_letterPicked) fill = ACCENT;
        if (disabled) ink = MUTED;
    }
    if (dis->itemState & ODS_SELECTED) fill = MUTED;

    FillRect(dis->hDC, &dis->rcItem, g_bgBrush);
    HBRUSH br = CreateSolidBrush(fill);
    HGDIOBJ oldBrush = SelectObject(dis->hDC, br);
    HGDIOBJ oldPen = SelectObject(dis->hDC, GetStockObject(NULL_PEN));
    RECT r = dis->rcItem;
    RoundRect(dis->hDC, r.left, r.top, r.right, r.bottom, 16, 16);
    SelectObject(dis->hDC, oldBrush);
    SelectObject(dis->hDC, oldPen);
    DeleteObject(br);

    HGDIOBJ oldFont = SelectObject(dis->hDC, (HFONT)SendMessageA(dis->hwndItem, WM_GETFONT, 0, 0));
    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, ink);
    DrawTextA(dis->hDC, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dis->hDC, oldFont);
}

// ==================== Input ====================
void OnCellClick(HWND hwnd, int index) {
    if (!IsHumanTurn()) return;
    int r = index / g_cols, c = index % g_cols;

    if (g_game == 12) {
        if (g_letterPicked == 0) {
            SetWindowTextA(g_status, "Pick a letter below first");
            return;
        }
        char letter = (char)('A' + g_letterPicked - 1);
        if (g_charGame->submit_move(bgf::Move<char>(r, c, letter))) {
            g_letterPicked = 0;
            UpdateCharScreen(hwnd);
        }
        return;
    }

    if (g_game == 2) {
        if (g_picked == 0) {
            SetWindowTextA(g_status, "Pick a number below first");
            return;
        }
        if (g_intGame->submit_move(bgf::Move<int>(r, c, g_picked))) {
            g_picked = 0;
            UpdateIntScreen(hwnd);
        }
        return;
    }

    if (g_game == 4) {
        char s = g_charGame->get_current_player().get_symbol();
        if (g_selRow == -1) {
            if (g_charGame->get_board().get_cell(r, c) == s) {
                g_selRow = r;
                g_selCol = c;
                SetWindowTextA(g_status, "Pick an adjacent empty square");
            }
            return;
        } else {
            if (g_charGame->submit_move(bgf::Move<char>(r, c, s, g_selRow, g_selCol))) {
                g_selRow = g_selCol = -1;
                UpdateCharScreen(hwnd);
            } else if (g_charGame->get_board().get_cell(r, c) == s) {
                g_selRow = r;
                g_selCol = c;
            }
            return;
        }
    }

    char s = g_charGame->get_current_player().get_symbol();
    if (g_charGame->submit_move(bgf::Move<char>(r, c, s)))
        UpdateCharScreen(hwnd);
}

LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_SIZE:
        Layout(hwnd);
        return 0;

    case WM_DRAWITEM:
        DrawButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_CTLCOLORSTATIC:
        SetBkColor((HDC)wParam, BG);
        SetTextColor((HDC)wParam, TEXT);
        return (LRESULT)g_bgBrush;

    case WM_ERASEBKGND: {
        RECT rc; GetClientRect(hwnd, &rc);
        FillRect((HDC)wParam, &rc, g_bgBrush);
        return 1;
    }

    case WM_TIMER:
        if (g_inGame && !IsHumanTurn()) {
            if (g_game == 2) { g_intGame->step_ai(); UpdateIntScreen(hwnd); }
            else { g_charGame->step_ai(); UpdateCharScreen(hwnd); }
        }
        return 0;

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id >= 1 && id <= 12) ShowPlayerSelect(hwnd, id);
        else if (id == 13) PostQuitMessage(0);
        else if ((id >= 200 && id <= 202) || (id >= 300 && id <= 302)) {
            if (id < 300) g_p1Type = id - 199; else g_p2Type = id - 299;
            InvalidateRect(hwnd, nullptr, TRUE);
            for (const Item& it : g_items) InvalidateRect(it.hwnd, nullptr, TRUE);
        }
        else if (id == 400) StartGame(hwnd);
        else if (id == 401 || id == 402) ShowMainMenu(hwnd);
        else if (id >= 500 && id <= 541 && g_inGame) OnCellClick(hwnd, id - 500);
        else if (id >= 601 && id <= 609 && g_inGame) {
            g_picked = id - 600;
            for (int n = 1; n <= 9; ++n) InvalidateRect(g_numbers[n], nullptr, TRUE);
        }
        else if (id >= 700 && id <= 725 && g_inGame) {
            g_letterPicked = id - 699;
            for (int i = 0; i < 26; ++i)
                if (g_letters[i]) InvalidateRect(g_letters[i], nullptr, TRUE);
        }
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

HFONT MakeFont(int size, int weight) {
    return CreateFontA(size, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_SWISS, "Segoe UI");
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    g_titleFont = MakeFont(46, FW_BOLD);
    g_bigFont = MakeFont(48, FW_BOLD);
    g_uiFont = MakeFont(21, FW_SEMIBOLD);
    g_bgBrush = CreateSolidBrush(BG);

    WNDCLASSA wc = {};
    wc.lpfnWndProc = MenuWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "MainMenuWindow";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    WNDCLASSA popupClass = wc;
    popupClass.lpfnWndProc = PopupProc;
    popupClass.lpszClassName = "GameOverPopup";
    RegisterClassA(&popupClass);

    HWND hwnd = CreateWindowA("MainMenuWindow", "FCAI Board Games",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 900, 800,
        nullptr, nullptr, hInstance, nullptr);

    ShowMainMenu(hwnd);
    ShowWindow(hwnd, SW_MAXIMIZE);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}

