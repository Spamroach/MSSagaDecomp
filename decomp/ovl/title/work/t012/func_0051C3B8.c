#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern Task *D_005439D8;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern WinNormalParam D_00543998;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern u8 D_0052ECE8[];
extern u8 D_0052ED08[];
extern u8 D_00543930[];
extern u8 D_00543978[];
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
/* code */
/* Creates the frame and the inner panel of the item sort window. */
void func_0051C3B8(void)
{
    WinDrawInitParam init;
    ItemSortWinWork *work;

    work = (ItemSortWinWork *)D_005439D8->state;
    D_00543998.unk0 = work->camera;
    D_00543998.unk4 = 0x53A;
    D_00543998.unk8 = 0xE;
    D_00543998.unkC = 0x3E;
    D_00543998.unk10 = 0xED;
    D_00543998.unk14 = 0xE9;
    D_00543998.unk1C = 0xFF;
    D_00543998.unk18 = 0xFF;
    D_00543998.unk20 = 0x9E;
    D_00543998.unk24 = 0;
    D_00543998.unk28 = 0;
    D_00543998.unk2C = 9;
    D_00543998.unk30 = 9;
    D_00543998.unk34 = 0;
    D_00543998.unk38 = D_00543930;
    D_00543998.unk3C = D_00543978;
    WIN_NormalDrawInit(&D_00543998);
    init.unk0 = work->camera;
    init.unk4 = 0x53F;
    init.unk8 = 0xED;
    init.unkC = 0xE9;
    init.unk10 = 1;
    init.unk14 = D_0052ED08;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_0052ECE8;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
