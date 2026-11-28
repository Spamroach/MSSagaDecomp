#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KaizoLvInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 pad3; s32 unk4; s32 x; s32 y; s32 camera; s32 priority; } KaizoLvInfoWinWork;
extern Task *D_006C4028;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C3FE8;
extern u8 D_006C3F80[];
extern u8 D_006C3FC8[];
extern u8 D_006A7B38[];
extern u8 D_006A7B50[];
extern u8 D_006A7E50[];
extern u8 D_006A7E68[];
/* code */
/* Sets up the upgrade level info window's frame and its contents panel. */
void func_0068EF28(void)
{
    WinDrawInitParam init;
    KaizoLvInfoWinWork *work;

    work = (KaizoLvInfoWinWork *)D_006C4028->state;
    D_006C3FE8.unk0 = work->camera;
    D_006C3FE8.unk4 = 0x26D;
    D_006C3FE8.unk8 = work->x;
    D_006C3FE8.unkC = work->y;
    D_006C3FE8.unk10 = 0xF7;
    D_006C3FE8.unk14 = 0x4A;
    D_006C3FE8.unk1C = 0xFF;
    D_006C3FE8.unk18 = 0xFF;
    D_006C3FE8.unk20 = work->priority;
    D_006C3FE8.unk24 = 0;
    D_006C3FE8.unk28 = 0;
    D_006C3FE8.unk2C = 0;
    D_006C3FE8.unk30 = 0;
    D_006C3FE8.unk34 = 0;
    D_006C3FE8.unk38 = D_006C3F80;
    D_006C3FE8.unk3C = D_006C3FC8;
    WIN_NormalDrawInit(&D_006C3FE8);
    init.unk0 = work->camera;
    init.unk4 = 0x272;
    init.unk8 = 0xF7;
    init.unkC = 0x4A;
    init.unk10 = 0x31;
    init.unk14 = D_006A7E68;
    init.unk18 = (s32)D_006A7B38;
    init.unk1C = D_006A7E50;
    init.unk20 = 0;
    init.unk24 = (s32)D_006A7B50;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
