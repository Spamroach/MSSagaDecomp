#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u8 D_006A7AE8[];
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern u8 D_006C3F18[];
extern Task *D_006C3F78;
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern u8 D_006C3ED0[];
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern WinNormalParam D_006C3F38;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern u8 D_006A7B08[];
/* code */
/* Creates the frame and the inner panel of the item sort window. */
void func_0068E138(void)
{
    WinDrawInitParam init;
    ItemSortWinWork *work;

    work = (ItemSortWinWork *)D_006C3F78->state;
    D_006C3F38.unk0 = work->camera;
    D_006C3F38.unk4 = 0x53A;
    D_006C3F38.unk8 = 0xE;
    D_006C3F38.unkC = 0x3E;
    D_006C3F38.unk10 = 0xED;
    D_006C3F38.unk14 = 0xE9;
    D_006C3F38.unk1C = 0xFF;
    D_006C3F38.unk18 = 0xFF;
    D_006C3F38.unk20 = 0x9E;
    D_006C3F38.unk24 = 0;
    D_006C3F38.unk28 = 0;
    D_006C3F38.unk2C = 9;
    D_006C3F38.unk30 = 9;
    D_006C3F38.unk34 = 0;
    D_006C3F38.unk38 = D_006C3ED0;
    D_006C3F38.unk3C = D_006C3F18;
    WIN_NormalDrawInit(&D_006C3F38);
    init.unk0 = work->camera;
    init.unk4 = 0x53F;
    init.unk8 = 0xED;
    init.unkC = 0xE9;
    init.unk10 = 1;
    init.unk14 = D_006A7B08;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_006A7AE8;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
