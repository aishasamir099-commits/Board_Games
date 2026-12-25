# FCAI Board Games

Twelve board games written in C++ on top of one shared, templated framework. The games can be played in the console, and there is also a Windows GUI.

## Games

| Menu | Game | Board | How to win | Computer players | Code |
|---|---|---|---|---|---|
| 1 | Classic X-O | 3x3 | Three in a line | Random, AI | `XO_Game` |
| 2 | SUS Tic-Tac-Toe | 3x3 | Players place `s` or `u`; score the most `s-u-s` lines | Random, AI | `SUS_Game` |
| 3 | Four-in-a-row | 6x7 | Four in a line (pieces can go in any empty cell) | Random, AI | `Four_IAR` |
| 4 | 5x5 Tic-Tac-Toe | 5x5 | Most three-in-a-row sequences after 24 moves | Random, AI | `FiveByFiveXO_Game3` |
| 5 | Word Tic-Tac-Toe | 3x3 | Complete a dictionary word, forwards or backwards | Random, AI | `WordMatching_Game4` |
| 6 | Misère Tic-Tac-Toe | 3x3 | Making three in a line **loses** | Random, AI | `Misere_Game` |
| 7 | Diamond Tic-Tac-Toe | Diamond (13 cells) | A line of 3 and a line of 4, in different directions, sharing a cell | Random, AI | `6Diamond_Game` |
| 8 | 4x4 Tic-Tac-Toe | 4x4 | Slide your pieces to make three in a line | Random, AI | `FourByFour_Game7` |
| 9 | Pyramid Tic-Tac-Toe | Rows of 1, 3, 5 | Three in a line | Random, AI | `Pyramid_Game8` |
| 10 | Numerical Tic-Tac-Toe | 3x3 | Odd vs. even numbers; complete a line that sums to 15 | Random | `Numerical_Game9` |
| 11 | Infinity Tic-Tac-Toe | 3x3 | Three in a line; the oldest mark disappears as play goes on | Random | `Infinity_Game11` |
| 12 | Memory Tic-Tac-Toe | 3x3 | Three in a line, with marks hidden until the end | Random, AI | `Memory_XO_Game` |

## Getting started

You need a C++17 (or newer) compiler. Run these commands from the project folder.

### Console version

```bash
g++ -std=c++17 -o BoardGames main.cpp XO_Game.cpp Memory_XO_Game.cpp SUS_Game.cpp Four_IAR.cpp FiveByFiveXO_Game3.cpp WordMatching_Game4.cpp Misere_Game.cpp 6Diamond_Game.cpp FourByFour_Game7.cpp Pyramid_Game8.cpp Numerical_Game9.cpp Infinity_Game11.cpp
./BoardGames
```

The Word game reads `dic.txt` from the folder you run the program in.

### Windows GUI (MinGW)

```bash
g++ -std=c++17 -o BoardGamesGUI GUI_Menu.cpp XO_Game.cpp Memory_XO_Game.cpp SUS_Game.cpp Four_IAR.cpp FiveByFiveXO_Game3.cpp WordMatching_Game4.cpp Misere_Game.cpp 6Diamond_Game.cpp FourByFour_Game7.cpp Pyramid_Game8.cpp Numerical_Game9.cpp Infinity_Game11.cpp -mwindows -lgdi32
```

## How to play (console)

1. Pick a game from the menu, or `0` to exit.
2. Enter each player's name and type (Human, Random, or AI where available).
3. Enter moves as `row column`, counting from `0`.
   - Word: `row column letter`, for example `0 1 A`
   - Numerical: `row column number`
   - 4x4: first the piece to move, then where to move it

## Architecture

Everything is built on `BoardGame_Framework.h` (namespace `bgf`):

| Class | Responsibility |
|---|---|
| `Move<T>` | A target cell, a symbol, and an optional origin cell |
| `Board<T>` | Game rules and board state |
| `Player<T>` / `RandomPlayer<T>` | Who chooses the moves |
| `UI<T>` / `ConsoleUI<T>` | Input and output |
| `GameEngine<T>` | Turns, and win, loss and draw checks |

### Adding a game

1. Derive from `Board<T>` and implement `update_board`, `is_win` and `is_draw`.
2. Derive from `ConsoleUI<T>` and implement `setup_players` and `get_human_move`.
3. For computer players, implement `get_valid_moves`; for a custom AI, derive from `Player<T>`.
4. Add the game to the menu in `main.cpp`.

## Team

Aisha Samir, Haneen Maher, Nour Ashmawy, Yomna Youssef
