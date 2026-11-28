#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiInfoWinWork { u8 state; u8 unk1; s8 fade; s8 closing; s32 charaNo; s32 camera; } SobiInfoWinWork;
extern Task *D_006C5330;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C52F0;
extern u8 D_006C5288[];
extern u8 D_006C52D0[];
extern u8 D_006A88F0[];
extern u8 D_006A8908[];
extern u8 D_006A8948[];
extern u8 D_006A89A8[];
extern u8 D_006A89B8[];
/* code */
/* Sets up the equipment info window's list panel and its frame. */
void func_00696AA8(void)
{
    WinDrawInitParam init;
    SobiInfoWinWork *work;

    work = (SobiInfoWinWork *)D_006C5330->state;
    D_006C52F0.unk0 = work->camera;
    D_006C52F0.unk4 = 0x2D9;
    D_006C52F0.unk8 = 0x101;
    D_006C52F0.unkC = 0xB2;
    D_006C52F0.unk10 = 0xF7;
    D_006C52F0.unk14 = 0xAD;
    D_006C52F0.unk1C = 0xFF;
    D_006C52F0.unk18 = 0xFF;
    D_006C52F0.unk20 = 0x94;
    D_006C52F0.unk24 = 0;
    D_006C52F0.unk28 = 0;
    D_006C52F0.unk2C = 6;
    D_006C52F0.unk30 = 6;
    D_006C52F0.unk34 = 0;
    D_006C52F0.unk38 = D_006C5288;
    D_006C52F0.unk3C = D_006C52D0;
    WIN_NormalDrawInit(&D_006C52F0);
    init.unk0 = work->camera;
    init.unk4 = 0x2DE;
    init.unk8 = 0xF7;
    init.unkC = 0xAD;
    init.unk10 = 9;
    init.unk14 = D_006A89A8;
    init.unk18 = (s32)D_006A89B8;
    init.unk1C = D_006A88F0;
    init.unk20 = (s32)D_006A8908;
    init.unk24 = (s32)D_006A8948;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
