#include "Dbl.h"

int main(void) {
    Board *board = createBoard(8, 8);
    if (board == NULL) {
        printf("Failed to create board\n");
        return 1;
    }

    // Test: put values into cells with setCell(board, row, col, value).
    setCell(board, 0, 0, 'A');   // top-left corner
    setCell(board, 0, 7, 'B');   // top-right corner
    setCell(board, 7, 0, 'C');   // bottom-left corner
    setCell(board, 7, 7, 'D');   // bottom-right corner
    setCell(board, 3, 4, 'X');   // row 3, column 4

    // Off the board, so setCell refuses it and returns false.
    if (!setCell(board, 8, 8, 'Z')) {
        printf("setCell(8, 8) rejected: off the board\n");
    }

    printBoard(board);
    freeBoard(board);
    return 0;
}
