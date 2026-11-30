#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; s8 unk5; s8 unk6; s8 unk7; s8 unk8; s8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; u32 unk40; } SntCmdWork;
extern u8 D_005C8340[];
extern u8 D_005C80E0[];
extern u8 D_005C8108[];
extern u8 D_005C81B0[];
extern u8 D_005C82E0[];
/* code */
/* Creates the window frame prims of the battle command menu. */
void func_00582890(SntCmdWork *work)
{
    WinDrawInitParam param;

    param.unk0 = work->unk3C;
    param.unk4 = work->unk34;
    param.unk8 = 0x57;
    param.unkC = 0x79;
    param.unk10 = 0x19;
    param.unk14 = D_005C8340;
    param.unk18 = (s32)D_005C80E0;
    param.unk1C = D_005C8108;
    param.unk20 = (s32)D_005C81B0;
    param.unk24 = (s32)D_005C82E0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}
