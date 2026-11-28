#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiSetUpPiece { s32 tex; u16 prim; u16 item; u16 x; u16 y; } SobiSetUpPiece;
typedef struct SobiSetUpCell { u16 item; u16 x; u16 y; } SobiSetUpCell;
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; u8 unk3; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; u8 pad12[0xA]; s32 unk1C; s32 unk20; s32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u16 saveSelPiece; u16 savePieceX; u16 savePieceY; u16 saveCursorX; u16 saveCursorY; u8 pad216[2]; SobiSetUpPiece savePieces[7]; SobiSetUpCell saveGrid[8][8]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
extern Task *D_006C53E0;
/* code */
/* Swaps the equipment set-up board (grid, pieces, selection and cursor) with the window's backup copy. */
void func_0069CBE0(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    SobiSetUpPiece piece;
    SobiSetUpCell cell;
    s32 i;
    s32 j;
    s32 k;
    u8 selPiece;
    s16 pieceX;
    s16 pieceY;
    s16 cursorX;
    s16 cursorY;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            cell = work->grid[i][j];
            work->grid[i][j] = work->saveGrid[i][j];
            work->saveGrid[i][j] = cell;
        }
    }
    for (k = 0; k < 7; k++) {
        piece = work->pieces[k];
        work->pieces[k] = work->savePieces[k];
        work->savePieces[k] = piece;
    }
    selPiece = work->selPiece;
    work->selPiece = work->saveSelPiece;
    work->saveSelPiece = selPiece;
    pieceX = work->pieceX;
    work->pieceX = work->savePieceX;
    work->savePieceX = pieceX;
    pieceY = work->pieceY;
    work->pieceY = work->savePieceY;
    work->savePieceY = pieceY;
    cursorX = work->cursorX;
    work->cursorX = work->saveCursorX;
    work->saveCursorX = cursorX;
    cursorY = work->cursorY;
    work->cursorY = work->saveCursorY;
    work->saveCursorY = cursorY;
}
