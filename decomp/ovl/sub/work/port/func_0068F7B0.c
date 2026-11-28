#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u8 D_006C4078[];
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern u16 D_006A7EA0[];
extern u8 D_006C4030[];
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern WinNormalParam D_006C4098;
extern Task *D_006A7EE8;
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
extern u8 D_006A7EC0[];
extern void WIN_NormalDrawInit(WinNormalParam *param);
/* code */
/* Sets up the confirmation window's frame and its cursor panel. */
void func_0068F7B0(void)
{
    WinDrawInitParam init;
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    D_006C4098.unk0 = work->unk44;
    D_006C4098.unk4 = 0x267;
    D_006C4098.unk8 = 0x70;
    D_006C4098.unkC = 0x59;
    D_006C4098.unk10 = 0x120;
    D_006C4098.unk14 = 0xC3;
    D_006C4098.unk1C = 0xFF;
    D_006C4098.unk18 = 0xFF;
    D_006C4098.unk20 = 0xB2;
    D_006C4098.unk24 = 0;
    D_006C4098.unk28 = 0;
    D_006C4098.unk2C = 9;
    D_006C4098.unk30 = 9;
    D_006C4098.unk34 = 0;
    D_006C4098.unk38 = D_006C4030;
    D_006C4098.unk3C = D_006C4078;
    WIN_NormalDrawInit(&D_006C4098);
    D_006A7EA0[9] = work->width;
    init.unk0 = work->unk44;
    init.unk4 = 0x26C;
    init.unk8 = 0x120;
    init.unkC = 0xC3;
    init.unk10 = 1;
    init.unk14 = D_006A7EC0;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A7EA0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
