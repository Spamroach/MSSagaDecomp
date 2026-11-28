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
/* Converts a screen position to the set-up board's cell (0xFF, 0xFF when it is outside the board). */
void func_0069C090(s16 x, s16 y, u8 *col, u8 *row)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 cellX;
    s32 cellY;

    if (x < 6 || y < 0x5A) {
        *col = 0xFF;
        *row = 0xFF;
        return;
    }
    cellX = (x - 6) / 29;
    cellY = (y - 0x5A) / 29;
    if (cellX < 0 || cellY < 0 || cellX > work->cols - 1 || cellY > work->rows - 1) {
        *col = 0xFF;
        *row = 0xFF;
        return;
    }
    *col = cellX;
    *row = cellY;
}
