#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20

typedef enum {
    PIECE_NONE = 0,
    PIECE_I,
    PIECE_O,
    PIECE_T,
    PIECE_S,
    PIECE_Z,
    PIECE_J,
    PIECE_L
} PieceType;

typedef enum {
    MOVE_NONE = 0,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_DOWN,
    MOVE_ROTATE,
    MOVE_DROP
} TetrisMove;

typedef struct {
    int board[BOARD_HEIGHT][BOARD_WIDTH];
    PieceType current_piece;
    int rotation;
    int x;
    int y;
    int score;
    int lines;
    bool game_over;
} TetrisGame;

void tg_init(TetrisGame *game);
bool tg_can_place(const TetrisGame *game, PieceType piece, int rotation, int x, int y);
bool tg_tick(TetrisGame *game, TetrisMove move);

#endif
