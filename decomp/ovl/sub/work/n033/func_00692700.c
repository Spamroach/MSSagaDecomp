#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PartsInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; s8 cursor; s8 suspend; u8 unk6; u8 redraw; s32 chara; s32 x; s32 y; s32 camera; s32 unk18; u16 item[10]; s32 result; u8 unk34; u8 pad35[3]; } PartsInfoWinWork;
extern Task *D_006C44A0;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C4460;
extern u8 D_006C43F8[];
extern u8 D_006C4440[];
extern u8 D_006A8610[];
extern u8 D_006A84F8[];
extern u8 D_006A85B0[];
/* code */
/* Sets up the parts info window's frame and its contents drawing from the task's position and camera. */
void func_00692700(void)
{
    WinDrawInitParam init;
    PartsInfoWinWork *work;

    work = (PartsInfoWinWork *)D_006C44A0->state;
    D_006C4460.unk0 = work->camera;
    D_006C4460.unk4 = 0x2AB;
    D_006C4460.unk8 = work->x;
    D_006C4460.unkC = work->y;
    D_006C4460.unk10 = 0xF7;
    D_006C4460.unk14 = 0xF2;
    D_006C4460.unk1C = 0xFF;
    D_006C4460.unk18 = 0xFF;
    D_006C4460.unk20 = work->unk18;
    D_006C4460.unk24 = 0;
    D_006C4460.unk28 = 0;
    D_006C4460.unk2C = 0;
    D_006C4460.unk30 = 0;
    D_006C4460.unk34 = 0;
    D_006C4460.unk38 = D_006C43F8;
    D_006C4460.unk3C = D_006C4440;
    WIN_NormalDrawInit(&D_006C4460);
    init.unk0 = work->camera;
    init.unk4 = 0x2B0;
    init.unk8 = 0xF7;
    init.unkC = 0xF2;
    init.unk10 = 0xD;
    init.unk14 = D_006A8610;
    init.unk18 = 0;
    init.unk1C = D_006A84F8;
    init.unk20 = (s32)D_006A85B0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
