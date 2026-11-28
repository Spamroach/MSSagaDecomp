#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiSetUpPiece { s32 tex; u16 prim; u16 item; u16 x; u16 y; } SobiSetUpPiece;
typedef struct SobiSetUpCell { u16 item; u16 x; u16 y; } SobiSetUpCell;
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; u8 unk3; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; u8 pad12[0xA]; s32 unk1C; s32 unk20; s32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u8 pad20C[0x1E0]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
extern Task *D_006C53E0;
typedef struct SobiPieceSize { u8 pad0[6]; s16 width; s16 height; } SobiPieceSize;
extern SobiPieceSize D_006A89F0[];
/* code */
/* Picks up the piece lying on board cell (col, row): selects it, clears its cells and moves the held-piece position there. */
void func_0069C2A0(s32 col, s32 row)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 item;
    s32 x;
    s32 y;
    s32 i;
    s32 j;

    item = work->grid[row][col].item;
    if (item == 0xFFFF) {
        return;
    }
    x = work->grid[row][col].x;
    y = work->grid[row][col].y;
    for (i = 0; i < 7 && (work->pieces[i].x != x || work->pieces[i].y != y || work->pieces[i].item != item || work->selPiece == i); i++) {
    }
    work->selPiece = i;
    for (i = 0; i < work->rows; i++) {
        for (j = 0; j < work->cols; j++) {
            if (work->grid[i][j].item == item && work->grid[i][j].x == x && work->grid[i][j].y == y) {
                work->grid[i][j].item = 0xFFFF;
                work->grid[i][j].x = 0xFF;
                work->grid[i][j].y = 0xFF;
            }
        }
    }
    work->pieceX = x * 29 + 6;
    work->pieceY = y * 29 + 0x5A;
}
