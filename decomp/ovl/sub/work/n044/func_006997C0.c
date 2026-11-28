#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiSetUpPiece { s32 tex; u16 prim; u16 item; u16 x; u16 y; } SobiSetUpPiece;
typedef struct SobiSetUpCell { u16 item; u16 x; u16 y; } SobiSetUpCell;
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; u8 unk3; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; u8 pad12[0xA]; s32 unk1C; s32 unk20; s32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u8 pad20C[0x1E0]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
extern Task *D_006C53E0;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C53A0;
extern u8 D_006C5338[];
extern u8 D_006C5380[];
extern u8 D_006A89C8[];
extern u8 D_006A8FA0[];
extern u8 D_006A94C8[];
extern u8 D_006A9650[];
extern u8 D_006A9AD0[];
extern u8 D_006A9B08[];
/* code */
/* Sets up the equipment setup window's panel and its frame. */
void func_006997C0(void)
{
    WinDrawInitParam init;
    SobiSetUpWinWork *work;

    work = (SobiSetUpWinWork *)D_006C53E0->state;
    D_006C53A0.unk0 = work->unk3FC;
    D_006C53A0.unk4 = 0x485;
    D_006C53A0.unk8 = 5;
    D_006C53A0.unkC = 0x38;
    D_006C53A0.unk10 = 0xF4;
    D_006C53A0.unk14 = 0x170;
    D_006C53A0.unk1C = 0xFF;
    D_006C53A0.unk18 = 0xFF;
    D_006C53A0.unk20 = 0x94;
    D_006C53A0.unk24 = 0;
    D_006C53A0.unk28 = 0;
    D_006C53A0.unk2C = 0;
    D_006C53A0.unk30 = 0;
    D_006C53A0.unk34 = 0;
    D_006C53A0.unk38 = D_006C5338;
    D_006C53A0.unk3C = D_006C5380;
    WIN_NormalDrawInit(&D_006C53A0);
    init.unk0 = work->unk3FC;
    init.unk4 = 0x48A;
    init.unk8 = 0xF4;
    init.unkC = 0x170;
    init.unk10 = 0xA0;
    init.unk14 = D_006A9B08;
    init.unk18 = (s32)D_006A89C8;
    init.unk1C = D_006A8FA0;
    init.unk20 = (s32)D_006A94C8;
    init.unk24 = (s32)D_006A9650;
    init.unk28 = (s32)D_006A9AD0;
    WIN_DrawInit(&init);
}
