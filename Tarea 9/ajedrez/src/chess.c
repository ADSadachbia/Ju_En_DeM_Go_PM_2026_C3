#include "chess.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static Piece make_piece(PieceType t, Color c) {
    Piece p; p.type = t; p.color = c; p.has_moved = false; return p;
}
static Piece empty_piece(void) { Piece p; p.type = EMPTY; p.color = NONE; p.has_moved = false; return p; }

bool in_bounds(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }
Piece piece_at(const Game *g, int r, int c) { return g->board[r][c]; }

void game_init(Game *g) {
    memset(g, 0, sizeof(*g));
    for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) g->board[r][c] = empty_piece();
    PieceType back[8] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int c = 0; c < 8; c++) {
        g->board[0][c] = make_piece(back[c], BLACK);
        g->board[1][c] = make_piece(PAWN, BLACK);
        g->board[6][c] = make_piece(PAWN, WHITE);
        g->board[7][c] = make_piece(back[c], WHITE);
    }
    g->turn = WHITE;
    g->en_passant_r = -1; g->en_passant_c = -1;
    g->white_castle_k = g->white_castle_q = true;
    g->black_castle_k = g->black_castle_q = true;
    g->game_over = false;
    g->winner = NONE;
    snprintf(g->status, sizeof(g->status), "Turno de Blancas. Selecciona una pieza.");
}

char piece_char(Piece p) {
    char ch = '.';
    switch (p.type) {
        case PAWN: ch = 'P'; break;
        case KNIGHT: ch = 'N'; break;
        case BISHOP: ch = 'B'; break;
        case ROOK: ch = 'R'; break;
        case QUEEN: ch = 'Q'; break;
        case KING: ch = 'K'; break;
        default: ch = '.'; break;
    }
    if (p.color == BLACK && ch != '.') ch = (char)tolower((unsigned char)ch);
    return ch;
}

static bool path_clear(const Game *g, int fr, int fc, int tr, int tc) {
    int dr = (tr > fr) - (tr < fr);
    int dc = (tc > fc) - (tc < fc);
    int r = fr + dr, c = fc + dc;
    while (r != tr || c != tc) {
        if (g->board[r][c].type != EMPTY) return false;
        r += dr; c += dc;
    }
    return true;
}

static bool can_piece_attack(const Game *g, int fr, int fc, int tr, int tc) {
    Piece p = g->board[fr][fc];
    if (p.type == EMPTY) return false;
    int dr = tr - fr, dc = tc - fc;
    int adr = abs(dr), adc = abs(dc);
    switch (p.type) {
        case PAWN: {
            int dir = (p.color == WHITE) ? -1 : 1;
            return dr == dir && adc == 1;
        }
        case KNIGHT:
            return (adr == 2 && adc == 1) || (adr == 1 && adc == 2);
        case BISHOP:
            if (adr != adc) return false;
            return path_clear(g, fr, fc, tr, tc);
        case ROOK:
            if (dr != 0 && dc != 0) return false;
            return path_clear(g, fr, fc, tr, tc);
        case QUEEN:
            if (dr == 0 || dc == 0 || adr == adc) return path_clear(g, fr, fc, tr, tc);
            return false;
        case KING:
            return adr <= 1 && adc <= 1;
        default: return false;
    }
}

bool is_square_attacked(const Game *g, int r, int c, Color by) {
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) {
        Piece p = g->board[i][j];
        if (p.color != by) continue;
        if (can_piece_attack(g, i, j, r, c)) return true;
    }
    return false;
}

static bool find_king(const Game *g, Color color, int *kr, int *kc) {
    for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) {
        Piece p = g->board[r][c];
        if (p.type == KING && p.color == color) { *kr = r; *kc = c; return true; }
    }
    return false;
}

bool is_in_check(const Game *g, Color color) {
    int kr, kc;
    if (!find_king(g, color, &kr, &kc)) return false;
    Color opp = (color == WHITE) ? BLACK : WHITE;
    return is_square_attacked(g, kr, kc, opp);
}

static bool pseudo_legal_move(const Game *g, int fr, int fc, int tr, int tc, PieceType promotion) {
    if (!in_bounds(fr,fc) || !in_bounds(tr,tc)) return false;
    if (fr == tr && fc == tc) return false;
    Piece p = g->board[fr][fc];
    if (p.type == EMPTY || p.color != g->turn) return false;
    Piece target = g->board[tr][tc];
    if (target.type != EMPTY && target.color == p.color) return false;

    int dr = tr - fr, dc = tc - fc;
    int adr = abs(dr), adc = abs(dc);
    int dir = (p.color == WHITE) ? -1 : 1;
    int start_row = (p.color == WHITE) ? 6 : 1;
    int promo_row = (p.color == WHITE) ? 0 : 7;

    switch (p.type) {
        case PAWN: {
            /* forward */
            if (dc == 0) {
                if (dr == dir && target.type == EMPTY) {
                    if (tr == promo_row) return promotion == QUEEN || promotion == ROOK || promotion == BISHOP || promotion == KNIGHT;
                    return promotion == EMPTY;
                }
                if (fr == start_row && dr == 2*dir && target.type == EMPTY && g->board[fr+dir][fc].type == EMPTY) return promotion == EMPTY;
                return false;
            }
            /* capture */
            if (adc == 1 && dr == dir) {
                if (target.type != EMPTY && target.color != p.color) {
                    if (tr == promo_row) return promotion == QUEEN || promotion == ROOK || promotion == BISHOP || promotion == KNIGHT;
                    return promotion == EMPTY;
                }
                /* en passant */
                if (target.type == EMPTY && g->en_passant_r == tr && g->en_passant_c == tc) {
                    Piece cap = g->board[fr][tc];
                    if (cap.type == PAWN && cap.color != p.color) return promotion == EMPTY;
                }
            }
            return false;
        }
        case KNIGHT:
            return (adr == 2 && adc == 1) || (adr == 1 && adc == 2);
        case BISHOP:
            return adr == adc && path_clear(g, fr, fc, tr, tc);
        case ROOK:
            return (dr == 0 || dc == 0) && path_clear(g, fr, fc, tr, tc);
        case QUEEN:
            return (dr == 0 || dc == 0 || adr == adc) && path_clear(g, fr, fc, tr, tc);
        case KING:
            if (adr <= 1 && adc <= 1) return true;
            /* castling */
            if (dr == 0 && adc == 2 && !p.has_moved && !is_in_check(g, p.color)) {
                if (tc == 6) { /* king side */
                    bool can = (p.color == WHITE) ? g->white_castle_k : g->black_castle_k;
                    if (!can) return false;
                    Piece rook = g->board[fr][7];
                    if (rook.type != ROOK || rook.color != p.color || rook.has_moved) return false;
                    if (!path_clear(g, fr, fc, fr, 7)) return false;
                    Color opp = (p.color == WHITE) ? BLACK : WHITE;
                    if (is_square_attacked(g, fr, 5, opp) || is_square_attacked(g, fr, 6, opp)) return false;
                    return true;
                }
                if (tc == 2) { /* queen side */
                    bool can = (p.color == WHITE) ? g->white_castle_q : g->black_castle_q;
                    if (!can) return false;
                    Piece rook = g->board[fr][0];
                    if (rook.type != ROOK || rook.color != p.color || rook.has_moved) return false;
                    if (g->board[fr][1].type != EMPTY) return false;
                    if (!path_clear(g, fr, fc, fr, 0)) return false;
                    Color opp = (p.color == WHITE) ? BLACK : WHITE;
                    if (is_square_attacked(g, fr, 3, opp) || is_square_attacked(g, fr, 2, opp)) return false;
                    return true;
                }
            }
            return false;
        default: return false;
    }
}

static void apply_move_raw(Game *g, int fr, int fc, int tr, int tc, PieceType promotion, Game *out) {
    *out = *g;
    Piece p = out->board[fr][fc];
    out->en_passant_r = -1; out->en_passant_c = -1;
    /* en passant capture */
    if (p.type == PAWN && fc != tc && out->board[tr][tc].type == EMPTY) {
        out->board[fr][tc] = empty_piece();
    }
    /* castling */
    if (p.type == KING && abs(tc - fc) == 2) {
        if (tc == 6) { out->board[fr][5] = out->board[fr][7]; out->board[fr][5].has_moved = true; out->board[fr][7] = empty_piece(); }
        if (tc == 2) { out->board[fr][3] = out->board[fr][0]; out->board[fr][3].has_moved = true; out->board[fr][0] = empty_piece(); }
    }

    out->board[tr][tc] = p;
    out->board[tr][tc].has_moved = true;
    out->board[fr][fc] = empty_piece();

    if (p.type == PAWN && abs(tr - fr) == 2) {
        out->en_passant_r = (fr + tr) / 2;
        out->en_passant_c = fc;
    }
    if (p.type == PAWN && (tr == 0 || tr == 7)) {
        out->board[tr][tc].type = (promotion == EMPTY) ? QUEEN : promotion;
    }

    /* update castling rights */
    if (p.type == KING) {
        if (p.color == WHITE) { out->white_castle_k = out->white_castle_q = false; }
        else { out->black_castle_k = out->black_castle_q = false; }
    }
    if (p.type == ROOK) {
        if (fr == 7 && fc == 0) out->white_castle_q = false;
        if (fr == 7 && fc == 7) out->white_castle_k = false;
        if (fr == 0 && fc == 0) out->black_castle_q = false;
        if (fr == 0 && fc == 7) out->black_castle_k = false;
    }
    /* captured rook */
    if (tr == 7 && tc == 0) out->white_castle_q = false;
    if (tr == 7 && tc == 7) out->white_castle_k = false;
    if (tr == 0 && tc == 0) out->black_castle_q = false;
    if (tr == 0 && tc == 7) out->black_castle_k = false;

    out->turn = (g->turn == WHITE) ? BLACK : WHITE;
}

bool is_legal_move(Game *g, int fr, int fc, int tr, int tc, PieceType promotion) {
    if (!pseudo_legal_move(g, fr, fc, tr, tc, promotion)) return false;
    Game next;
    apply_move_raw(g, fr, fc, tr, tc, promotion, &next);
    if (is_in_check(&next, g->turn)) return false;
    return true;
}

bool make_move(Game *g, int fr, int fc, int tr, int tc, PieceType promotion) {
    if (!is_legal_move(g, fr, fc, tr, tc, promotion)) return false;
    Game next;
    apply_move_raw(g, fr, fc, tr, tc, promotion, &next);
    *g = next;
    update_game_status(g);
    return true;
}

bool has_any_legal_move(Game *g, Color color) {
    Color saved = g->turn;
    g->turn = color;
    for (int fr = 0; fr < 8; fr++) for (int fc = 0; fc < 8; fc++) {
        Piece p = g->board[fr][fc];
        if (p.type == EMPTY || p.color != color) continue;
        for (int tr = 0; tr < 8; tr++) for (int tc = 0; tc < 8; tc++) {
            PieceType promos[] = {EMPTY, QUEEN, ROOK, BISHOP, KNIGHT};
            int n = (p.type == PAWN && (tr == 0 || tr == 7)) ? 5 : 1;
            for (int i = 0; i < n; i++) {
                if (promos[i] == EMPTY && p.type == PAWN && (tr == 0 || tr == 7)) continue;
                if (is_legal_move(g, fr, fc, tr, tc, promos[i])) { g->turn = saved; return true; }
            }
        }
    }
    g->turn = saved;
    return false;
}

void update_game_status(Game *g) {
    if (g->game_over) return;
    Color t = g->turn;
    bool in_check = is_in_check(g, t);
    bool has_move = has_any_legal_move(g, t);
    if (in_check && !has_move) {
        g->game_over = true;
        g->winner = (t == WHITE) ? BLACK : WHITE;
        snprintf(g->status, sizeof(g->status), "Jaque mate! Ganan %s.", g->winner == WHITE ? "Blancas" : "Negras");
    } else if (!in_check && !has_move) {
        g->game_over = true;
        g->winner = NONE;
        snprintf(g->status, sizeof(g->status), "Ahogado! Empate.");
    } else if (in_check) {
        snprintf(g->status, sizeof(g->status), "Jaque! Turno de %s.", t == WHITE ? "Blancas" : "Negras");
    } else {
        snprintf(g->status, sizeof(g->status), "Turno de %s.", t == WHITE ? "Blancas" : "Negras");
    }
}
