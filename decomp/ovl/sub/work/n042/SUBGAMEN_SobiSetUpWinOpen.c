#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiSetUpPiece { s32 tex; u16 prim; u16 item; u16 x; u16 y; } SobiSetUpPiece;
typedef struct SobiSetUpCell { u16 item; u16 x; u16 y; } SobiSetUpCell;
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; u8 unk3; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; u8 pad12[0xA]; s32 unk1C; s32 unk20; s32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u16 saveSelPiece; u16 savePieceX; u16 savePieceY; u16 saveCursorX; u16 saveCursorY; u8 pad216[2]; SobiSetUpPiece savePieces[7]; SobiSetUpCell saveGrid[8][8]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
extern Task *D_006C53E0;
extern void func_006998E8(Task *task);
extern s32 SubWinNaibu_SobiHenkoKanoChk(u8 memberNo);
extern void func_006997C0(void);
/* code */
/* Opens the equipment set-up window for a party member (or re-opens the suspended one). */
void SUBGAMEN_SobiSetUpWinOpen(u8 memberNo)
{
    SobiSetUpWinWork *work;

    if (D_006C53E0 != NULL) {
        work = (SobiSetUpWinWork *)D_006C53E0->state;
        work->state = 3;
        work->result = -1;
        return;
    }
    D_006C53E0 = SYS_RgstTask(func_006998E8, sizeof(SobiSetUpWinWork), 0xFE);
    work = (SobiSetUpWinWork *)D_006C53E0->state;
    work->state = 0;
    work->memberNo = memberNo;
    work->unk2 = memberNo;
    work->unk1C = 0;
    work->unk8 = 0;
    work->unk3 = 0;
    work->unk24 = 0;
    work->unk20 = 0;
    work->unk6 = 0;
    work->unk7 = 0;
    work->result = -1;
    work->selPiece = 0xFF;
    work->readId = -1;
    work->unk4 = 4;
    work->holdPiece = 0xFF;
    work->unk3EC = -1;
    work->unk3FC = 3;
    work->unk3F4 = -1;
    work->canChange = SubWinNaibu_SobiHenkoKanoChk(memberNo);
    func_006997C0();
}
