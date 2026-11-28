#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unk1; s16 unk2; s16 fade; u8 pad6[2]; s32 unk8; s32 unkC; s32 unk10; u32 lastVsync; } Sub6A2358Work;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern Task *D_006C6C34;
extern u8 D_006AD570[];
extern u8 D_006AD588[];
extern u8 D_006AD868[];
/* code */
/* Sets up the panels of the enemy data window (frame, four small panels and the contents panel). */
void func_006A2358(void)
{
    WinDrawInitParam init;
    Sub6A2358Work *work = (Sub6A2358Work *)D_006C6C34->state;

    init.unk0 = 0x12;
    init.unk4 = 0x297;
    init.unk8 = 0x1F0;
    init.unkC = 0x3C;
    init.unk10 = 9;
    init.unk14 = D_006AD868;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A0;
    init.unk8 = 0xF6;
    init.unkC = 0xD3;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xA;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xA2;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A1;
    init.unk8 = 0xB6;
    init.unkC = 0x14;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xB;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xB4;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A2;
    init.unk8 = 0xB6;
    init.unkC = 0x14;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xC;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xC6;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A3;
    init.unk8 = 0x136;
    init.unkC = 0x28;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xD;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xD8;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = work->unkC;
    init.unk4 = 0x2A4;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xE;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xEA;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
