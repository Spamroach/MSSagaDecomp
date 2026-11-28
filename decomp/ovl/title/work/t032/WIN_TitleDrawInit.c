#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern u8 D_00531358[];
extern void func_005290C0(u8 *prims, u8 *work, s32 width, s32 height);
extern void func_00529270(u8 *work, s32 width, s32 height);
extern void WIN_DrawInit(WinDrawInitParam *param);
/* code */
/* Creates the prims of a window with a title bar. */
void WIN_TitleDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_005290C0(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00529270(param->unk3C + 0x1E, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_00531358;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
