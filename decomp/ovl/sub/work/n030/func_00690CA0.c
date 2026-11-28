#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSInfoWinWork { u8 state; u8 fade; u8 unk2; u8 mode; s16 val[7]; u8 pad12[2]; s32 chara; s32 x; s32 y; s32 prim; s32 camera; s32 unk28; } MSInfoWinWork;
extern Task *D_006C43E8;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_TitleDrawInit(WinNormalParam *param);
extern WinNormalParam D_006C43A8;
extern u8 D_006C42E8[];
extern u8 D_006C4330[];
/* code */
/* Sets up the mobile suit info window's titled frame from the task's position and prim settings. */
void func_00690CA0(void)
{
    MSInfoWinWork *work;

    work = (MSInfoWinWork *)D_006C43E8->state;
    D_006C43A8.unk0 = work->camera;
    D_006C43A8.unk4 = work->prim;
    D_006C43A8.unk8 = work->x;
    D_006C43A8.unkC = work->y;
    D_006C43A8.unk10 = 0xF7;
    D_006C43A8.unk14 = 0x75;
    D_006C43A8.unk1C = 0xFF;
    D_006C43A8.unk18 = 0xFF;
    D_006C43A8.unk20 = work->unk28;
    D_006C43A8.unk24 = 0;
    D_006C43A8.unk28 = 0;
    D_006C43A8.unk2C = 0;
    D_006C43A8.unk30 = 0;
    D_006C43A8.unk34 = 0;
    D_006C43A8.unk38 = D_006C42E8;
    D_006C43A8.unk3C = D_006C4330;
    WIN_TitleDrawInit(&D_006C43A8);
}
