#include "tetris.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const int PIECES[8][4][4][4] = {
    /* PIECE_NONE */
    {{{0}}},

    /* PIECE_I */
    {
        {
            {0,0,0,0},
            {1,1,1,1},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,0,1,0},
            {0,0,1,0},
            {0,0,1,0},
            {0,0,1,0}
        },
        {
            {0,0,0,0},
            {0,0,0,0},
            {1,1,1,1},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,0,0},
            {0,1,0,0},
            {0,1,0,0}
        }
    },

    /* PIECE_O */
    {
        {
            {0,0,0,0},
            {0,1,1,0},
            {0,1,1,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {0,1,1,0},
            {0,1,1,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {0,1,1,0},
            {0,1,1,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {0,1,1,0},
            {0,1,1,0},
            {0,0,0,0}
        }
    },

    /* PIECE_T */
    {
        {
            {0,1,0,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,1,0},
            {0,1,0,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {1,1,1,0},
            {0,1,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {1,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    },

    /* PIECE_S */
    {
        {
            {0,1,1,0},
            {1,1,0,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,1,0},
            {0,0,1,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {0,1,1,0},
            {1,1,0,0},
            {0,0,0,0}
        },
        {
            {1,0,0,0},
            {1,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    },

    /* PIECE_Z */
    {
        {
            {1,1,0,0},
            {0,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,0,1,0},
            {0,1,1,0},
            {0,1,0,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {1,1,0,0},
            {0,1,1,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {1,1,0,0},
            {1,0,0,0},
            {0,0,0,0}
        }
    },

    /* PIECE_J */
    {
        {
            {1,0,0,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,1,0},
            {0,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {1,1,1,0},
            {0,0,1,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,0,0},
            {1,1,0,0},
            {0,0,0,0}
        }
    },

    /* PIECE_L */
    {
        {
            {0,0,1,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,0,0},
            {0,1,1,0},
            {0,0,0,0}
        },
        {
            {0,0,0,0},
            {1,1,1,0},
            {1,0,0,0},
            {0,0,0,0}
        },
        {
            {1,1,0,0},
            {0,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    }
};

static void spawn_piece(TetrisGame *game) {
    game->current_piece = (PieceType)((rand() % 7) + 1);
    game->rotation = 0;
    game->x = BOARD_WIDTH / 2 - 2;
    game->y = 0;

    if (!tg_can_place(game, game->current_piece, game->rotation, game->x, game->y)) {
        game->game_over = true;
    }
}

static void lock_piece(TetrisGame *game) {
    for (int py = 0; py < 4; py++) {
        for (int px = 0; px < 4; px++) {
            if (PIECES[game->current_piece][game->rotation][py][px]) {
                int bx = game->x + px;
                int by = game->y + py;
                if (bx >= 0 && bx < BOARD_WIDTH && by >= 0 && by < BOARD_HEIGHT) {
                    game->board[by][bx] = (int)game->current_piece;
                }
            }
        }
    }
}

static int clear_full_lines(TetrisGame *game) {
    int cleared = 0;
    for (int y = BOARD_HEIGHT - 1; y >= 0; y--) {
        bool full = true;
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (game->board[y][x] == 0) {
                full = false;
                break;
            }
        }
        if (full) {
            cleared++;
            for (int row = y; row > 0; row--) {
                for (int x = 0; x < BOARD_WIDTH; x++) {
                    game->board[row][x] = game->board[row - 1][x];
                }
            }
            for (int x = 0; x < BOARD_WIDTH; x++) {
                game->board[0][x] = 0;
            }
            y++; /* recheck current row index after shifting lines down */
        }
    }
    return cleared;
}

void tg_init(TetrisGame *game) {
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = true;
    }
    memset(game->board, 0, sizeof(game->board));
    game->score = 0;
    game->lines = 0;
    game->game_over = false;
    spawn_piece(game);
}

bool tg_can_place(const TetrisGame *game, PieceType piece, int rotation, int x, int y) {
    if (piece == PIECE_NONE) return false;
    int rot = ((rotation % 4) + 4) % 4;

    for (int py = 0; py < 4; py++) {
        for (int px = 0; px < 4; px++) {
            if (PIECES[piece][rot][py][px]) {
                int bx = x + px;
                int by = y + py;

                if (bx < 0 || bx >= BOARD_WIDTH || by >= BOARD_HEIGHT) {
                    return false;
                }
                if (by >= 0 && game->board[by][bx] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool tg_tick(TetrisGame *game, TetrisMove move) {
    if (game->game_over) return false;

    int next_x = game->x;
    int next_y = game->y;
    int next_rot = game->rotation;

    switch (move) {
        case MOVE_LEFT:
            next_x--;
            if (tg_can_place(game, game->current_piece, game->rotation, next_x, game->y)) {
                game->x = next_x;
            }
            break;
        case MOVE_RIGHT:
            next_x++;
            if (tg_can_place(game, game->current_piece, game->rotation, next_x, game->y)) {
                game->x = next_x;
            }
            break;
        case MOVE_ROTATE:
            next_rot = (game->rotation + 1) % 4;
            if (tg_can_place(game, game->current_piece, next_rot, game->x, game->y)) {
                game->rotation = next_rot;
            }
            break;
        case MOVE_DOWN:
            next_y++;
            if (tg_can_place(game, game->current_piece, game->rotation, game->x, next_y)) {
                game->y = next_y;
                game->score += 1;
            }
            break;
        case MOVE_DROP:
            while (tg_can_place(game, game->current_piece, game->rotation, game->x, game->y + 1)) {
                game->y++;
                game->score += 2;
            }
            break;
        case MOVE_NONE:
        default:
            break;
    }

    /* Gravity step */
    if (tg_can_place(game, game->current_piece, game->rotation, game->x, game->y + 1)) {
        game->y++;
    } else {
        lock_piece(game);
        int cleared = clear_full_lines(game);
        if (cleared > 0) {
            game->lines += cleared;
            game->score += cleared * cleared * 100;
        }
        spawn_piece(game);
    }

    return !game->game_over;
}
