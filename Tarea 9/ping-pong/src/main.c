#define _DEFAULT_SOURCE
#include "game.h"
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static void init_ncurses(void) {
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    if (has_colors()) {
        start_color();
        use_default_colors();
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    init_ncurses();

    int h, w;
    getmaxyx(stdscr, h, w);
    if (h < 20 || w < 60) {
        nodelay(stdscr, FALSE);
        erase();
        mvprintw(0, 0, "La terminal es muy pequena. Minimo recomendado: 60x20.");
        mvprintw(1, 0, "Presiona cualquier tecla para salir.");
        refresh();
        getch();
        endwin();
        return 1;
    }

    Game game;
    game_init(&game, w, h);

    const unsigned int tick_us = 50000; /* ~20 FPS */
    while (game.running) {
        int ch;
        while ((ch = getch()) != ERR) {
            game_handle_input(&game, ch);
        }

        int nh, nw;
        getmaxyx(stdscr, nh, nw);
        if (nh != game.height || nw != game.width) {
            if (nh >= 20 && nw >= 60) {
                int sl = game.score_left, sr = game.score_right;
                game_init(&game, nw, nh);
                game.score_left = sl;
                game.score_right = sr;
            }
        }

        game_update(&game);
        game_draw(&game);
        usleep(tick_us);
    }

    endwin();
    return 0;
}
