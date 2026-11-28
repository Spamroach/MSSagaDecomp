#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTownWinWork { u8 state; u8 loadState; s8 fade; s8 closing; s32 cursorAnim; WinPadWork pad; s32 result; s32 readId; s32 texture; s32 camera; } SelectTownWinWork;
extern Task *D_006C5240;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_TitleScrollDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C5248;
extern u8 D_006C5148[];
extern u8 D_006C51C8[];
extern u8 D_006A88A8[];
extern u8 D_006A88B8[];
extern u8 D_006A88C8[];
extern u8 D_006A88E8[];
/* code */
/* Sets up the town select window's scrolling list panel and its frame. */
void func_00696150(void)
{
    WinDrawInitParam init;
    SelectTownWinWork *work;

    work = (SelectTownWinWork *)D_006C5240->state;
    D_006C5248.unk0 = work->camera;
    D_006C5248.unk4 = 0x582;
    D_006C5248.unk8 = 8;
    D_006C5248.unkC = 0x2F;
    D_006C5248.unk10 = 0xF8;
    D_006C5248.unk14 = 0x178 - (8 - work->pad.unk0) * 0x18;
    D_006C5248.unk1C = 0xFF;
    D_006C5248.unk18 = 0xFF;
    D_006C5248.unk20 = 0x9E;
    D_006C5248.unk24 = 0x27;
    D_006C5248.unk28 = 0xC0;
    D_006C5248.unk2C = work->pad.unk0;
    D_006C5248.unk30 = work->pad.unk2;
    D_006C5248.unk34 = 0;
    D_006C5248.unk38 = D_006C5148;
    D_006C5248.unk3C = D_006C51C8;
    WIN_TitleScrollDrawInit(&D_006C5248);
    init.unk0 = work->camera;
    init.unk4 = 0x58D;
    init.unk8 = 0xF8;
    init.unkC = 0x178;
    init.unk10 = 2;
    init.unk14 = D_006A88E8;
    init.unk18 = (s32)D_006A88A8;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A88C8;
    init.unk24 = (s32)D_006A88B8;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
