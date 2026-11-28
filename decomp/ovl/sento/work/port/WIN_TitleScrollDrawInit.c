#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
typedef struct WincmnLinkF4 { B3dRGBA color; s16 x; s16 y; u16 w; u16 h; s16 unkC; u16 unkE; u8 unk10; u8 unk11; } WincmnLinkF4;
extern void func_0058C618(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width);
extern u8 D_005CA008[];
typedef struct WincmnLinkG4 { B3dRGBA color[4]; s16 x; s16 y; u16 w; u16 h; s16 unk18; u16 unk1A; u8 unk1C; u8 unk1D; } WincmnLinkG4;
extern void func_0058C290(WincmnLinkF4 *frame, WincmnLinkG4 *back, s32 width, s32 height);
extern void func_0058C440(WincmnLinkG4 *bar, s32 width, s32 height);
/* code */
/* Creates the prims of a window with a title bar and a scroll bar. */
void WIN_TitleScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_0058C290(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_0058C440(param->unk3C + 0x1E, param->unk10, param->unk14);
    func_0058C618(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 11;
    init.unk14 = D_005CA008;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
