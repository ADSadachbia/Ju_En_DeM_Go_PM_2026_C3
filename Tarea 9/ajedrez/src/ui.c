#include "ui.h"
#include <ncurses.h>
#include <ctype.h>
#include <string.h>

static void draw_board(Game *g, int cur_r, int cur_c, int sel_r, int sel_c) {
    erase();
    mvprintw(0, 2, "Ajedrez TUI - Dos jugadores");
    mvprintw(1, 2, "Flechas: mover cursor  Enter/Espacio: seleccionar  N: nueva  Q: salir");
    mvprintw(2, 2, "Promocion automatica a reina (presiona q/r/b/n antes de mover peon a ultima fila)");

    int top = 4, left = 4;
    for (int c = 0; c < 8; c++) mvaddch(top - 1, left + c * 4 + 2, 'a' + c);
    for (int r = 0; r < 8; r++) {
        mvaddch(top + r * 2, left - 2, '8' - r);
        for (int c = 0; c < 8; c++) {
            int y = top + r * 2;
            int x = left + c * 4;
            bool dark = (r + c) % 2 == 1;
            bool is_cur = (r == cur_r && c == cur_c);
            bool is_sel = (r == sel_r && c == sel_c);
            if (is_sel) attron(A_REVERSE);
            else if (is_cur) attron(A_BOLD);
            mvprintw(y, x, "[ %c ]", piece_char(g->board[r][c]));
            if (is_sel) attroff(A_REVERSE);
            else if (is_cur) attroff(A_BOLD);
            if (dark) { /* visual hint */ }
        }
    }
    mvprintw(top + 16, 2, "Estado: %s", g->status);
    mvprintw(top + 17, 2, "Cursor: %c%d", 'a' + cur_c, 8 - cur_r);
    if (sel_r != -1) mvprintw(top + 18, 2, "Seleccion: %c%d", 'a' + sel_c, 8 - sel_r);
    else mvprintw(top + 18, 2, "Seleccion: -   ");
    refresh();
}

static PieceType prompt_promotion(void) {
    mvprintw(22, 2, "Promocion (q/r/b/n): ");
    clrtoeol();
    refresh();
    nodelay(stdscr, FALSE);
    int ch;
    while ((ch = getch())) {
        ch = tolower(ch);
        if (ch == 'q') { nodelay(stdscr, TRUE); return QUEEN; }
        if (ch == 'r') { nodelay(stdscr, TRUE); return ROOK; }
        if (ch == 'b') { nodelay(stdscr, TRUE); return BISHOP; }
        if (ch == 'n') { nodelay(stdscr, TRUE); return KNIGHT; }
    }
    nodelay(stdscr, TRUE);
    return QUEEN;
}

void ui_init(void) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void ui_shutdown(void) {
    endwin();
}

void ui_run(Game *g) {
    int cur_r = 7, cur_c = 0;
    int sel_r = -1, sel_c = -1;
    int ch;
    draw_board(g, cur_r, cur_c, sel_r, sel_c);
    while ((ch = getch()) != 'Q' && ch != 'q') {
        if (ch == 'N' || ch == 'n') {
            game_init(g);
            sel_r = sel_c = -1;
            cur_r = 7; cur_c = 0;
            draw_board(g, cur_r, cur_c, sel_r, sel_c);
            continue;
        }
        if (g->game_over) { draw_board(g, cur_r, cur_c, sel_r, sel_c); continue; }
        if (ch == KEY_UP) { if (cur_r > 0) cur_r--; }
        else if (ch == KEY_DOWN) { if (cur_r < 7) cur_r++; }
        else if (ch == KEY_LEFT) { if (cur_c > 0) cur_c--; }
        else if (ch == KEY_RIGHT) { if (cur_c < 7) cur_c++; }
        else if (ch == '\n' || ch == ' ' || ch == KEY_ENTER) {
            Piece p = g->board[cur_r][cur_c];
            if (sel_r == -1) {
                if (p.type != EMPTY && p.color == g->turn) {
                    sel_r = cur_r; sel_c = cur_c;
                    snprintf(g->status, sizeof(g->status), "Pieza seleccionada. Elige destino.");
                } else {
                    snprintf(g->status, sizeof(g->status), "Selecciona una pieza de %s.", g->turn == WHITE ? "Blancas" : "Negras");
                }
            } else {
                if (sel_r == cur_r && sel_c == cur_c) {
                    sel_r = sel_c = -1;
                    snprintf(g->status, sizeof(g->status), "Seleccion cancelada.");
                } else {
                    Piece sp = g->board[sel_r][sel_c];
                    PieceType promo = EMPTY;
                    if (sp.type == PAWN && (cur_r == 0 || cur_r == 7)) {
                        promo = prompt_promotion();
                    }
                    if (make_move(g, sel_r, sel_c, cur_r, cur_c, promo)) {
                        sel_r = sel_c = -1;
                    } else {
                        /* if clicked own piece, switch selection */
                        if (p.type != EMPTY && p.color == g->turn) {
                            sel_r = cur_r; sel_c = cur_c;
                            snprintf(g->status, sizeof(g->status), "Movimiento ilegal. Nueva pieza seleccionada.");
                        } else {
                            snprintf(g->status, sizeof(g->status), "Movimiento ilegal. Intenta otro destino.");
                        }
                    }
                }
            }
        }
        draw_board(g, cur_r, cur_c, sel_r, sel_c);
    }
}
