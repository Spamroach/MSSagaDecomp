#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
extern Task *D_006C50D0;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_ScrollDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C50D8;
extern u8 D_006C5030[];
extern u8 D_006C50B0[];
extern u8 D_006A8630[];
extern u8 D_006A8640[];
extern u8 D_006A8658[];
extern u8 D_006A86F8[];
extern u8 D_006A8738[];
/* code */
/* Sets up the weapon select window's list panel (scrolling when the list is longer than the window) and its frame. */
void func_00694048(void)
{
    WinDrawInitParam init;
    SelectBusoWinWork *work;

    work = (SelectBusoWinWork *)D_006C50D0->state;
    D_006C50D8.unk0 = work->camera;
    D_006C50D8.unk4 = 0x58F;
    D_006C50D8.unk8 = 8;
    D_006C50D8.unkC = 0x38;
    D_006C50D8.unk10 = 0xF7;
    D_006C50D8.unk14 = 0x127 - (10 - work->pad.unk0) * 0x18;
    D_006C50D8.unk1C = 0xFF;
    D_006C50D8.unk18 = 0xFF;
    D_006C50D8.unk20 = 0xA8;
    D_006C50D8.unk24 = 0x25;
    D_006C50D8.unk28 = 0xF0;
    D_006C50D8.unk2C = work->pad.unk0;
    D_006C50D8.unk30 = work->pad.unk2;
    D_006C50D8.unk34 = 0;
    D_006C50D8.unk38 = D_006C5030;
    D_006C50D8.unk3C = D_006C50B0;
    if (work->pad.unk0 < work->pad.unk2) {
        WIN_ScrollDrawInit(&D_006C50D8);
    } else {
        WIN_NormalDrawInit(&D_006C50D8);
    }
    init.unk0 = work->camera;
    init.unk4 = 0x597;
    init.unk8 = 0xF7;
    init.unkC = 0x127 - (10 - work->pad.unk0) * 0x18;
    init.unk10 = 0xD;
    init.unk14 = D_006A8738;
    init.unk18 = (s32)D_006A8630;
    init.unk1C = D_006A8640;
    init.unk20 = (s32)D_006A86F8;
    init.unk24 = (s32)D_006A8658;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
