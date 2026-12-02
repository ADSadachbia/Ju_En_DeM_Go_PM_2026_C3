#ifndef CHESS_H
#define CHESS_H

#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE = 0, WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
    bool has_moved;
} Piece;

typedef struct {
    int from_r, from_c, to_r, to_c;
    PieceType promotion; /* for pawn promotion, 0 if none */
    bool is_en_passant;
    bool is_castling;
} Move;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Color turn;
    int en_passant_r; /* -1 if none */
    int en_passant_c;
    bool white_castle_k;
    bool white_castle_q;
    bool black_castle_k;
    bool black_castle_q;
    bool game_over;
    char status[128];
    Color winner; /* NONE for draw/ongoing */
} Game;

void game_init(Game *g);
bool in_bounds(int r, int c);
Piece piece_at(const Game *g, int r, int c);
bool is_square_attacked(const Game *g, int r, int c, Color by);
bool is_in_check(const Game *g, Color color);
bool is_legal_move(Game *g, int fr, int fc, int tr, int tc, PieceType promotion);
bool make_move(Game *g, int fr, int fc, int tr, int tc, PieceType promotion);
bool has_any_legal_move(Game *g, Color color);
void update_game_status(Game *g);
char piece_char(Piece p);

#endif
