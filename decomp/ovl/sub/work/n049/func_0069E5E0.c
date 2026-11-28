#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectItemWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; WinPadWork pad; s32 itemCount; s32 result; s32 camera; s32 flags; } SelectItemWinWork;
extern Task *D_006C6448;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_TitleScrollDrawInit(WinNormalParam *param);
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C6450;
extern u8 D_006C53F0[];
extern u8 D_006C5470[];
extern u8 D_006A9BF8[];
extern u8 D_006A9C08[];
extern u8 D_006A9DA8[];
extern u8 D_006A9DC8[];
/* code */
/* Sets up the item select window's scrolling list panel and its frame. */
void func_0069E5E0(void)
{
    WinDrawInitParam init;
    SelectItemWinWork *work;

    work = (SelectItemWinWork *)D_006C6448->state;
    D_006C6450.unk0 = work->camera;
    D_006C6450.unk4 = 0x41B;
    D_006C6450.unk8 = 8;
    D_006C6450.unkC = 0x38;
    D_006C6450.unk10 = 0x1F0;
    D_006C6450.unk14 = 0x178 - (0xD - work->pad.unk0) * 0x18;
    D_006C6450.unk1C = 0xFF;
    D_006C6450.unk18 = 0xFF;
    D_006C6450.unk20 = 0x94;
    D_006C6450.unk24 = 0x27;
    D_006C6450.unk28 = 0x142;
    D_006C6450.unk2C = work->pad.unk0;
    D_006C6450.unk30 = work->pad.unk2;
    D_006C6450.unk34 = 0;
    D_006C6450.unk38 = D_006C53F0;
    D_006C6450.unk3C = D_006C5470;
    WIN_TitleScrollDrawInit(&D_006C6450);
    init.unk0 = work->camera;
    init.unk4 = 0x426;
    init.unk8 = 0x1F0;
    init.unkC = 0x178;
    init.unk10 = 0x1B;
    init.unk14 = D_006A9DC8;
    init.unk18 = (s32)D_006A9BF8;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A9DA8;
    init.unk24 = (s32)D_006A9C08;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
