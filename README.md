# Dynamic Board Library

A small C library for creating and working with 2D character boards whose size is chosen at runtime. It's meant as a base for grid-based games and simulations, such as chess, checkers or tic-tac-toe.

```
A . . . . . . B
. . . . . . . .
. . . . . . . .
. . . . X . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
C . . . . . . D
```

## Building

You need `gcc` and `make`. The Makefile works on Linux and on Windows, from PowerShell, cmd or Git Bash.

```sh
make        # build the demo program (Dbl on Linux, Dbl.exe on Windows)
make run    # build and run it
make clean  # remove object files and the executable
```

On Ubuntu or WSL, install the tools with `sudo apt install build-essential`.

## Usage

Include the header and link against `src/Dbl.c`:

```c
#include "Dbl.h"

int main(void) {
    Board *board = createBoard(8, 8);    // 8 wide, 8 tall
    if (board == NULL) {
        return 1;
    }

    setCell(board, 0, 0, 'A');           // top-left
    setCell(board, 3, 4, 'X');           // row 3, column 4

    printBoard(board);
    freeBoard(board);
    return 0;
}
```

## API

| Function | Description |
| --- | --- |
| `Board *createBoard(int width, int height)` | Allocates a board with every cell set to `EMPTY_CELL` (`'.'`). Returns `NULL` if the size isn't positive or memory runs out. |
| `bool setCell(Board *board, int row, int col, char value)` | Writes `value` at `(row, col)`, where `(0, 0)` is the top-left. Returns `false` and changes nothing if the position is off the board. |
| `void printBoard(Board *board)` | Prints the board to stdout, one row per line. |
| `void freeBoard(Board *board)` | Frees the board and all its cells. Safe to call with `NULL`. |

Cells are stored as `board->cells[row][col]`, and the size is available as `board->width` and `board->height`.

The header also declares types for future work (`Position`, `Piece`, `PieceList`, `GameState`, `Player`, `PlayerList`) and ANSI color codes. No functions use them yet.

## Project layout

```
include/Dbl.h   public header: types and function declarations
src/Dbl.c       library implementation
src/main.c      demo program
Makefile        cross-platform build
```

## License

MIT. See [LICENSE](LICENSE).
