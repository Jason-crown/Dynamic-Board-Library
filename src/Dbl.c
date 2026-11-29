#include "Dbl.h"

// Allocates a width x height board with every cell set to EMPTY_CELL.
// Returns NULL if the size is invalid or memory runs out.
// The caller must release it with freeBoard().
Board *createBoard(int width, int height) {
    if (width <= 0 || height <= 0) {
        return NULL;
    }

    Board *board = (Board *)malloc(sizeof(Board));
    if (board == NULL) {
        return NULL;
    }
    board->width = width;
    board->height = height;

    board->cells = (char **)malloc(height * sizeof(char *));
    if (board->cells == NULL) {
        free(board);
        return NULL;
    }

    for (int i = 0; i < height; i++) {
        board->cells[i] = (char *)malloc(width * sizeof(char));
        if (board->cells[i] == NULL) {
            board->height = i; // only free the rows that were allocated
            freeBoard(board);
            return NULL;
        }
        memset(board->cells[i], EMPTY_CELL, width);
    }

    return board;
}

// Puts value at cells[row][col]. Top-left is (0, 0).
// Returns false (and changes nothing) if row/col is off the board.
bool setCell(Board *board, int row, int col, char value) {
    if (board == NULL || row < 0 || row >= board->height || col < 0 || col >= board->width) {
        return false;
    }
    board->cells[row][col] = value;
    return true;
}

void printBoard(Board *board) {
    for (int i = 0; i < board->height; i++) {
        for (int j = 0; j < board->width; j++) {
            printf("%c ", board->cells[i][j]);
        }
        printf("\n");
    }
}

void freeBoard(Board *board) {
    if (board == NULL) {
        return;
    }
    for (int i = 0; i < board->height; i++) {
        free(board->cells[i]);
    }
    free(board->cells);
    free(board);
}
