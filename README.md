# Chess Engine

A chess game for the terminal, written in C++17. Play against the built-in engine or against a friend on the same computer. It uses only the C++ standard library.

> **Want to play in your browser?** Try the web version, with a graphical board, premoves and sounds: [Chess-Engine-Web](https://github.com/AbdallahAbdalbasset/Chess-Engine-Web)

```
      a     b     c     d     e     f     g     h

8     BR    BN    BB    BQ    BK    BB    BN    BR    8

7     BP    BP    BP    BP    BP    BP    BP    BP    7

6     --    --    --    --    --    --    --    --    6

5     --    --    --    --    --    --    --    --    5

4     --    --    --    --    WP    --    --    --    4

3     --    --    --    --    --    --    --    --    3

2     WP    WP    WP    WP    --    WP    WP    WP    2

1     WR    WN    WB    WQ    WK    WB    WN    WR    1

      a     b     c     d     e     f     g     h

White played e2e4
Black to move (or help):
```

`W` is white and `B` is black, followed by the piece: `P` pawn, `R` rook, `N` knight, `B` bishop, `Q` queen, `K` king.

## Getting started

You need a compiler that supports C++17. The game has been built and tested on macOS.

```sh
git clone https://github.com/AbdallahAbdalbasset/Chess-engine.git
cd Chess-engine
g++ -std=c++17 -O2 -pthread main.cpp Board/Board.cpp Engine/Engine.cpp Board/Pieces/Sources/*.cpp Helper/Helper.cpp -o chess
./chess
```

Keep `-O2`: the engine has a fixed time per move, so a faster build searches deeper and plays better.

## How to play

When the game starts, it asks two questions:

1. **Difficulty:** how many seconds the engine can think per move, from `1` (easiest) to `60` (hardest). Press Enter for 5.
2. **Side:** white (`w`), black (`b`) or two players (`2`).

Then type your moves:

| Type | What it does |
|---|---|
| `e2e4` | Move the piece on e2 to e4 |
| `e2` | Show where the piece on e2 can go |
| `o-o` | Castle king side (`e1g1` or `e8g8` also works) |
| `o-o-o` | Castle queen side (`e1c1` or `e8c8` also works) |
| `go` | Let the engine play this move for you |
| `help` | List the commands |
| `quit` | Leave the game |

Capital letters, spaces and dashes don't matter, so `E2 - E4` works too. To capture en passant, type the square your pawn lands on, such as `e5d6`.

If a move isn't allowed, the game tells you why and lets you try again:

```
White to move (or help): a1a5
The rook on a1 can't move to a5. Type a1 to see its moves.
```

## Rules

Supported: all piece moves, castling, en passant, promotion, check, checkmate and stalemate.

Not supported yet:

- Promoting to anything other than a queen
- Draws by threefold repetition or the 50-move rule
- Draws by insufficient material, except when only the two kings are left

## How the engine works

- **Search:** minimax with alpha-beta pruning, split across 4 threads.
- **Time limit:** it searches one move deeper at a time for as long as the difficulty you chose allows, then plays the best move from the last search it completed.
- **Captures and checks:** at the end of each line it keeps following captures, and checks for a few moves, so it doesn't stop in the middle of an exchange.
- **Evaluation:** material, plus a score for where each piece stands. When one side is far ahead, the position of the kings also counts.

## Project structure

| Path | Contents |
|---|---|
| `main.cpp` | Starts the game |
| `Game.h` | User interface, game loop and sample positions |
| `Board/` | The board, and how each piece moves |
| `Engine/` | Move search and evaluation |
| `Helper/` | Playing and undoing moves, and the check, checkmate and legal move rules |
| `Tests/` | Piece tests (not run by the game) |

## Ideas for later

- Opening book
- Transposition table, to avoid searching the same position twice
- Bitboards, for faster move generation
