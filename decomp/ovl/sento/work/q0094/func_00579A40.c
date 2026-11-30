#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern u8 D_005C7010[];
extern u8 D_005C6E00[];
extern u8 D_005C6E18[];
extern u8 D_005C6FF0[];
extern void func_00579A40(void);
/* code */
/* Sets up the frame and contents panels of the analyse window. */
void func_00579A40(void)
{
    WinDrawInitParam init;
    Sub6A2358Work *work = (Sub6A2358Work *)D_00601750->state;

    init.unk0 = work->camera;
    init.unk4 = 0x297;
    init.unk8 = 0x1F0;
    init.unkC = 0x3C;
    init.unk10 = 0xC;
    init.unk14 = D_005C7010;
    init.unk18 = (s32)D_005C6E00;
    init.unk1C = D_005C6E18;
    init.unk20 = 0;
    init.unk24 = (s32)D_005C6FF0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = work->camera;
    init.unk4 = 0x2A3;
    init.unk8 = 0xF6;
    init.unkC = 0xD3;
    init.unk10 = 0x10;
    init.unk14 = D_005C7010 + 0xC;
    init.unk18 = (s32)D_005C6E00;
    init.unk1C = D_005C6E18 + 0xB4;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
