#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern Task *D_0052ED80;
extern WinNormalParam D_00543A48;
extern u8 D_005439E0[];
extern u8 D_00543A28[];
extern u16 D_0052ED38[];
extern u8 D_0052ED58[];
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
/* code */
/* Sets up the confirmation window's frame and its cursor panel. */
void func_0051D290(void)
{
    WinDrawInitParam init;
    KakuninWinWork *work = (KakuninWinWork *)D_0052ED80->state;

    D_00543A48.unk0 = work->unk44;
    D_00543A48.unk4 = 0x267;
    D_00543A48.unk8 = 0x70;
    D_00543A48.unkC = 0x59;
    D_00543A48.unk10 = 0x120;
    D_00543A48.unk14 = 0xC3;
    D_00543A48.unk1C = 0xFF;
    D_00543A48.unk18 = 0xFF;
    D_00543A48.unk20 = 0xB2;
    D_00543A48.unk24 = 0;
    D_00543A48.unk28 = 0;
    D_00543A48.unk2C = 9;
    D_00543A48.unk30 = 9;
    D_00543A48.unk34 = 0;
    D_00543A48.unk38 = D_005439E0;
    D_00543A48.unk3C = D_00543A28;
    WIN_NormalDrawInit(&D_00543A48);
    D_0052ED38[9] = work->width;
    init.unk0 = work->unk44;
    init.unk4 = 0x26C;
    init.unk8 = 0x120;
    init.unkC = 0xC3;
    init.unk10 = 1;
    init.unk14 = D_0052ED58;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_0052ED38;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
