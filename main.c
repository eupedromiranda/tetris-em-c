#include "tetris.h"
#include <gtk/gtk.h>
#include <stdbool.h>

#define CELL_SIZE 30
#define MARGIN_X 30
#define MARGIN_Y 30
#define SIDEBAR_WIDTH 190
#define WIN_WIDTH  (MARGIN_X * 2 + BOARD_WIDTH * CELL_SIZE + SIDEBAR_WIDTH)
#define WIN_HEIGHT (MARGIN_Y * 2 + BOARD_HEIGHT * CELL_SIZE)

static const int RENDER_PIECES[8][4][4][4] = {
    {{{0}}},
    {
        {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
        {{0,0,1,0},{0,0,1,0},{0,0,1,0},{0,0,1,0}},
        {{0,0,0,0},{0,0,0,0},{1,1,1,1},{0,0,0,0}},
        {{0,1,0,0},{0,1,0,0},{0,1,0,0},{0,1,0,0}}
    },
    {
        {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
        {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
        {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
        {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}}
    },
    {
        {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
        {{0,1,0,0},{0,1,1,0},{0,1,0,0},{0,0,0,0}},
        {{0,0,0,0},{1,1,1,0},{0,1,0,0},{0,0,0,0}},
        {{0,1,0,0},{1,1,0,0},{0,1,0,0},{0,0,0,0}}
    },
    {
        {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
        {{0,1,0,0},{0,1,1,0},{0,0,1,0},{0,0,0,0}},
        {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}},
        {{1,0,0,0},{1,1,0,0},{0,1,0,0},{0,0,0,0}}
    },
    {
        {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
        {{0,0,1,0},{0,1,1,0},{0,1,0,0},{0,0,0,0}},
        {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
        {{0,1,0,0},{1,1,0,0},{1,0,0,0},{0,0,0,0}}
    },
    {
        {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
        {{0,1,1,0},{0,1,0,0},{0,1,0,0},{0,0,0,0}},
        {{0,0,0,0},{1,1,1,0},{0,0,1,0},{0,0,0,0}},
        {{0,1,0,0},{0,1,0,0},{1,1,0,0},{0,0,0,0}}
    },
    {
        {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
        {{0,1,0,0},{0,1,0,0},{0,1,1,0},{0,0,0,0}},
        {{0,0,0,0},{1,1,1,0},{1,0,0,0},{0,0,0,0}},
        {{1,1,0,0},{0,1,0,0},{0,1,0,0},{0,0,0,0}}
    }
};

typedef struct {
    TetrisGame game;
    GtkWidget *canvas;
} AppState;

static void set_cairo_piece_color(cairo_t *cr, int piece) {
    switch (piece) {
        case PIECE_I: cairo_set_source_rgb(cr, 0.0, 0.85, 0.85); break;
        case PIECE_O: cairo_set_source_rgb(cr, 0.90, 0.82, 0.15); break;
        case PIECE_T: cairo_set_source_rgb(cr, 0.67, 0.27, 0.86); break;
        case PIECE_S: cairo_set_source_rgb(cr, 0.24, 0.82, 0.35); break;
        case PIECE_Z: cairo_set_source_rgb(cr, 0.88, 0.25, 0.25); break;
        case PIECE_J: cairo_set_source_rgb(cr, 0.25, 0.43, 0.90); break;
        case PIECE_L: cairo_set_source_rgb(cr, 0.92, 0.55, 0.18); break;
        default:      cairo_set_source_rgb(cr, 0.55, 0.55, 0.63); break;
    }
}

static gboolean on_draw(GtkWidget *widget, cairo_t *cr, gpointer user_data) {
    (void)widget;
    AppState *app = (AppState *)user_data;
    const TetrisGame *game = &app->game;

    /* Fundo */
    cairo_set_source_rgb(cr, 0.08, 0.09, 0.12);
    cairo_paint(cr);

    /* Área do tabuleiro */
    cairo_set_source_rgb(cr, 0.13, 0.14, 0.19);
    cairo_rectangle(cr, MARGIN_X, MARGIN_Y, BOARD_WIDTH * CELL_SIZE, BOARD_HEIGHT * CELL_SIZE);
    cairo_fill(cr);

    /* Blocos fixados */
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            int cell = game->board[y][x];
            if (cell != 0) {
                set_cairo_piece_color(cr, cell);
                cairo_rectangle(cr,
                    MARGIN_X + x * CELL_SIZE + 1,
                    MARGIN_Y + y * CELL_SIZE + 1,
                    CELL_SIZE - 2,
                    CELL_SIZE - 2);
                cairo_fill(cr);
            }
        }
    }

    /* Peça ativa */
    if (!game->game_over && game->current_piece != PIECE_NONE) {
        int rot = ((game->rotation % 4) + 4) % 4;
        set_cairo_piece_color(cr, (int)game->current_piece);
        for (int py = 0; py < 4; py++) {
            for (int px = 0; px < 4; px++) {
                if (RENDER_PIECES[game->current_piece][rot][py][px]) {
                    int bx = game->x + px;
                    int by = game->y + py;
                    if (by >= 0 && bx >= 0 && bx < BOARD_WIDTH && by < BOARD_HEIGHT) {
                        cairo_rectangle(cr,
                            MARGIN_X + bx * CELL_SIZE + 1,
                            MARGIN_Y + by * CELL_SIZE + 1,
                            CELL_SIZE - 2,
                            CELL_SIZE - 2);
                        cairo_fill(cr);
                    }
                }
            }
        }
    }

    /* Borda */
    cairo_set_source_rgb(cr, 0.45, 0.48, 0.58);
    cairo_set_line_width(cr, 2.0);
    cairo_rectangle(cr, MARGIN_X, MARGIN_Y, BOARD_WIDTH * CELL_SIZE, BOARD_HEIGHT * CELL_SIZE);
    cairo_stroke(cr);
    
    /* Configura fonte padrão para o painel e avisos */
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);

    int panel_x = MARGIN_X + BOARD_WIDTH * CELL_SIZE + 24;
    char buf[64];

    /* Pontuação */
    cairo_set_font_size(cr, 14.0);
    cairo_set_source_rgb(cr, 0.72, 0.76, 0.85);
    cairo_move_to(cr, panel_x, MARGIN_Y + 24);
    cairo_show_text(cr, "PONTOS");

    cairo_set_font_size(cr, 22.0);
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    g_snprintf(buf, sizeof(buf), "%d", game->score);
    cairo_move_to(cr, panel_x, MARGIN_Y + 52);
    cairo_show_text(cr, buf);

    /* Linhas eliminadas */
    cairo_set_font_size(cr, 14.0);
    cairo_set_source_rgb(cr, 0.72, 0.76, 0.85);
    cairo_move_to(cr, panel_x, MARGIN_Y + 100);
    cairo_show_text(cr, "LINHAS");

    cairo_set_font_size(cr, 22.0);
    cairo_set_source_rgb(cr, 0.24, 0.82, 0.35);
    g_snprintf(buf, sizeof(buf), "%d", game->lines);
    cairo_move_to(cr, panel_x, MARGIN_Y + 128);
    cairo_show_text(cr, buf);

    /* Aviso de Game Over sobre o tabuleiro */
    if (game->game_over) {
        int board_x = MARGIN_X;
        int board_y = MARGIN_Y;
        int board_w = BOARD_WIDTH * CELL_SIZE;
        int board_h = BOARD_HEIGHT * CELL_SIZE;

        /* Escurece levemente a área do tabuleiro */
        cairo_set_source_rgba(cr, 0.05, 0.06, 0.09, 0.75);
        cairo_rectangle(cr, board_x, board_y, board_w, board_h);
        cairo_fill(cr);

        /* Caixa de aviso centralizada */
        int box_w = board_w - 36;
        int box_h = 84;
        int box_x = board_x + 18;
        int box_y = board_y + (board_h - box_h) / 2;

        cairo_set_source_rgb(cr, 0.16, 0.18, 0.24);
        cairo_rectangle(cr, box_x, box_y, box_w, box_h);
        cairo_fill(cr);

        cairo_set_source_rgb(cr, 0.92, 0.28, 0.28);
        cairo_set_line_width(cr, 2.0);
        cairo_rectangle(cr, box_x, box_y, box_w, box_h);
        cairo_stroke(cr);

        cairo_set_font_size(cr, 20.0);
        cairo_set_source_rgb(cr, 1.0, 0.95, 0.95);
        cairo_move_to(cr, box_x + 24, box_y + 36);
        cairo_show_text(cr, "GAME OVER");

        cairo_set_font_size(cr, 12.0);
        cairo_set_source_rgb(cr, 0.80, 0.84, 0.92);
        cairo_move_to(cr, box_x + 24, box_y + 62);
        cairo_show_text(cr, "Pressione Q ou ESC para sair");
    }

    return FALSE;
}

static gboolean on_gravity_tick(gpointer user_data) {
    AppState *app = (AppState *)user_data;
    if (!app->game.game_over) {
        tg_tick(&app->game, MOVE_NONE);
        gtk_widget_queue_draw(app->canvas);
    }
    return TRUE; /* mantém o timer rodando */
}

static gboolean on_key_press(GtkWidget *widget, GdkEventKey *event, gpointer user_data) {
    AppState *app = (AppState *)user_data;
    TetrisGame *game = &app->game;

    switch (event->keyval) {
        case GDK_KEY_Escape:
        case GDK_KEY_q:
        case GDK_KEY_Q:
            gtk_widget_destroy(widget);
            return TRUE;
        default:
            break;
    }

    if (game->game_over) {
        return TRUE;
    }

    switch (event->keyval) {
        case GDK_KEY_Left:
        case GDK_KEY_a:
        case GDK_KEY_A:
            if (tg_can_place(game, game->current_piece, game->rotation, game->x - 1, game->y)) {
                game->x--;
            }
            break;
        case GDK_KEY_Right:
        case GDK_KEY_d:
        case GDK_KEY_D:
            if (tg_can_place(game, game->current_piece, game->rotation, game->x + 1, game->y)) {
                game->x++;
            }
            break;
        case GDK_KEY_Up:
        case GDK_KEY_w:
        case GDK_KEY_W: {
            int next_rot = (game->rotation + 1) % 4;
            if (tg_can_place(game, game->current_piece, next_rot, game->x, game->y)) {
                game->rotation = next_rot;
            }
            break;
        }
        case GDK_KEY_Down:
        case GDK_KEY_s:
        case GDK_KEY_S:
            tg_tick(game, MOVE_DOWN);
            break;
        case GDK_KEY_space:
            while (tg_can_place(game, game->current_piece, game->rotation, game->x, game->y + 1)) {
                game->y++;
                game->score += 2;
            }
            break;
        default:
            return FALSE;
    }

    gtk_widget_queue_draw(app->canvas);
    return TRUE;
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);

    AppState app;
    tg_init(&app.game);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Tetris em C (GTK)");
    gtk_window_set_default_size(GTK_WINDOW(window), WIN_WIDTH, WIN_HEIGHT);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);

    app.canvas = gtk_drawing_area_new();
    gtk_widget_set_size_request(app.canvas, WIN_WIDTH, WIN_HEIGHT);
    gtk_container_add(GTK_CONTAINER(window), app.canvas);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(app.canvas, "draw", G_CALLBACK(on_draw), &app);
    g_signal_connect(window, "key-press-event", G_CALLBACK(on_key_press), &app);

    guint timer_id = g_timeout_add(500, on_gravity_tick, &app);

    gtk_widget_show_all(window);
    gtk_main();

    g_source_remove(timer_id);
    return 0;
}
