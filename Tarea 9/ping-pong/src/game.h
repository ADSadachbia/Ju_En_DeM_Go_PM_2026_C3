#ifndef GAME_H
#define GAME_H

#include <ncurses.h>
#include <stdbool.h>

#define WIN_SCORE 5
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

typedef struct {
    int x;
    int y;
    int h;
} Paddle;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    int width;
    int height;
    Paddle left;
    Paddle right;
    Ball ball;
    int score_left;
    int score_right;
    bool running;
    bool paused;
    bool game_over;
    int winner; /* 1 left, 2 right */
} Game;

void game_init(Game *g, int width, int height);
void game_reset_ball(Game *g, int dir);
void game_update(Game *g);
void game_move_paddle(Game *g, Paddle *p, int dy);
void game_handle_input(Game *g, int ch);
void game_draw(const Game *g);

#endif
