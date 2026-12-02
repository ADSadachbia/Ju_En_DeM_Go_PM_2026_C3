#include "game.h"
#include <stdlib.h>
#include <string.h>

static int clamp(int v, int min, int max) {
    if (v < min) return min;
    if (v > max) return max;
    return v;
}

void game_reset_ball(Game *g, int dir) {
    g->ball.x = g->width / 2;
    g->ball.y = g->height / 2;
    g->ball.dx = dir;
    g->ball.dy = (rand() % 2 == 0) ? 1 : -1;
}

void game_init(Game *g, int width, int height) {
    memset(g, 0, sizeof(*g));
    g->width = width;
    g->height = height;
    g->left.x = 2;
    g->left.h = PADDLE_HEIGHT;
    g->left.y = height / 2 - g->left.h / 2;
    g->right.x = width - 3;
    g->right.h = PADDLE_HEIGHT;
    g->right.y = height / 2 - g->right.h / 2;
    g->score_left = 0;
    g->score_right = 0;
    g->running = true;
    g->paused = false;
    g->game_over = false;
    g->winner = 0;
    game_reset_ball(g, (rand() % 2 == 0) ? -1 : 1);
}

void game_move_paddle(Game *g, Paddle *p, int dy) {
    int ny = p->y + dy;
    ny = clamp(ny, 1, g->height - p->h - 2);
    p->y = ny;
}

static bool hits_paddle(const Ball *b, const Paddle *p) {
    if (b->x != p->x) return false;
    return b->y >= p->y && b->y < p->y + p->h;
}

void game_update(Game *g) {
    if (!g->running || g->paused || g->game_over) return;

    int nx = g->ball.x + g->ball.dx;
    int ny = g->ball.y + g->ball.dy;

    if (ny <= 1) {
        ny = 1;
        g->ball.dy = -g->ball.dy;
    } else if (ny >= g->height - 2) {
        ny = g->height - 2;
        g->ball.dy = -g->ball.dy;
    }

    Ball next = g->ball;
    next.x = nx;
    next.y = ny;

    if (g->ball.dx < 0 && hits_paddle(&next, &g->left)) {
        g->ball.dx = 1;
        nx = g->left.x + 1;
        if (ny < g->left.y + g->left.h / 2) g->ball.dy = -1;
        else if (ny > g->left.y + g->left.h / 2) g->ball.dy = 1;
    } else if (g->ball.dx > 0 && hits_paddle(&next, &g->right)) {
        g->ball.dx = -1;
        nx = g->right.x - 1;
        if (ny < g->right.y + g->right.h / 2) g->ball.dy = -1;
        else if (ny > g->right.y + g->right.h / 2) g->ball.dy = 1;
    }

    g->ball.x = nx;
    g->ball.y = ny;

    if (g->ball.x <= 0) {
        g->score_right++;
        if (g->score_right >= WIN_SCORE) {
            g->game_over = true;
            g->winner = 2;
        } else {
            game_reset_ball(g, 1);
        }
    } else if (g->ball.x >= g->width - 1) {
        g->score_left++;
        if (g->score_left >= WIN_SCORE) {
            g->game_over = true;
            g->winner = 1;
        } else {
            game_reset_ball(g, -1);
        }
    }
}

void game_handle_input(Game *g, int ch) {
    switch (ch) {
        case 'w': case 'W': game_move_paddle(g, &g->left, -1); break;
        case 's': case 'S': game_move_paddle(g, &g->left, 1); break;
        case KEY_UP: game_move_paddle(g, &g->right, -1); break;
        case KEY_DOWN: game_move_paddle(g, &g->right, 1); break;
        case 'p': case 'P':
            if (!g->game_over) g->paused = !g->paused;
            break;
        case 'r': case 'R':
            game_init(g, g->width, g->height);
            break;
        case 'q': case 'Q':
            g->running = false;
            break;
        default:
            break;
    }
}

static void draw_center_line(const Game *g) {
    for (int y = 1; y < g->height - 1; y++) {
        if (y % 2 == 0) mvaddch(y, g->width / 2, ACS_VLINE);
    }
}

void game_draw(const Game *g) {
    erase();
    box(stdscr, 0, 0);

    mvprintw(0, 2, " Ping Pong TUI ");
    mvprintw(0, g->width / 2 - 5, " %d : %d ", g->score_left, g->score_right);
    mvprintw(g->height - 1, 2, " W/S: Izq  Flechas: Der  P: Pausa  R: Reinicio  Q: Salir ");

    draw_center_line(g);

    for (int i = 0; i < g->left.h; i++) mvaddch(g->left.y + i, g->left.x, PADDLE_CHAR);
    for (int i = 0; i < g->right.h; i++) mvaddch(g->right.y + i, g->right.x, PADDLE_CHAR);
    mvaddch(g->ball.y, g->ball.x, BALL_CHAR);

    if (g->paused && !g->game_over) {
        mvprintw(g->height / 2, g->width / 2 - 4, "PAUSADO");
    }
    if (g->game_over) {
        const char *msg = (g->winner == 1) ? "Gana Jugador Izquierdo!" : "Gana Jugador Derecho!";
        mvprintw(g->height / 2, g->width / 2 - (int)strlen(msg) / 2, "%s", msg);
        mvprintw(g->height / 2 + 1, g->width / 2 - 11, "R: Reiniciar  Q: Salir");
    }

    refresh();
}
