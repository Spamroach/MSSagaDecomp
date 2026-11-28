#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PilotInfoWinWork { u8 state; u8 chara; u8 pad2[2]; s32 readId; s32 textures[3]; s32 prim; } PilotInfoWinWork;
extern Task *D_006C3AB0;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_NormalDrawInit(WinNormalParam *param);
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern WinNormalParam D_006C3A70;
extern u8 D_006C3A08[];
extern u8 D_006C3A50[];
extern u8 D_006A6C88[];
extern u8 D_006A6CF0[];
extern u8 D_006A6D28[];
extern u8 D_006A6F08[];
extern u8 D_006A6F48[];
/* code */
/* Sets up the pilot info window's frame and its contents panel. */
void func_006899F8(void)
{
    WinDrawInitParam init;
    PilotInfoWinWork *work;

    work = (PilotInfoWinWork *)D_006C3AB0->state;
    D_006C3A70.unk0 = work->prim;
    D_006C3A70.unk4 = 0x2BD;
    D_006C3A70.unk8 = 5;
    D_006C3A70.unkC = 0x38;
    D_006C3A70.unk10 = 0xF9;
    D_006C3A70.unk14 = 0x16F;
    D_006C3A70.unk1C = 0xFF;
    D_006C3A70.unk18 = 0xFF;
    D_006C3A70.unk20 = 0x94;
    D_006C3A70.unk24 = 0;
    D_006C3A70.unk28 = 0;
    D_006C3A70.unk2C = 0;
    D_006C3A70.unk30 = 0;
    D_006C3A70.unk34 = 0;
    D_006C3A70.unk38 = D_006C3A08;
    D_006C3A70.unk3C = D_006C3A50;
    WIN_NormalDrawInit(&D_006C3A70);
    init.unk0 = work->prim;
    init.unk4 = 0x2C2;
    init.unk8 = 0xF9;
    init.unkC = 0x16F;
    init.unk10 = 0x17;
    init.unk14 = D_006A6F48;
    init.unk18 = (s32)D_006A6C88;
    init.unk1C = D_006A6CF0;
    init.unk20 = (s32)D_006A6D28;
    init.unk24 = (s32)D_006A6F08;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
