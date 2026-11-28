#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnF4Data { B3dRGBA color; u8 pad4[8]; u8 prio; u8 padD[5]; } WincmnF4Data;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WincmnG4Data { B3dRGBA colors[4]; s16 x; s16 y; s16 w; s16 h; u8 prio; u8 pad19[5]; } WincmnG4Data;
typedef struct WincmnG4Param { WincmnG4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; s32 offX; s32 offY; f32 scale; } WincmnG4Param;
extern void WINCMN_DrawG4(WincmnG4Param *param);
typedef struct WincmnFT4Data { B3dRGBA color; u8 pad4[6]; u8 prio; u8 padB[5]; } WincmnFT4Data;
typedef struct WincmnFT4Param { WincmnFT4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnFT4Param;
extern void WINCMN_DrawFT4(WincmnFT4Param *param);
typedef struct WincmnGT4Tex { u8 pad0[6]; s16 w; s16 h; } WincmnGT4Tex;
typedef struct WincmnGT4Data { B3dRGBA colors[4]; s16 texNo; s16 x; s16 y; u8 prio; u8 pad17[5]; } WincmnGT4Data;
typedef struct WincmnGT4Param { WincmnGT4Data *data; WincmnGT4Tex *tex; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; s32 offX; s32 offY; f32 scale; } WincmnGT4Param;
extern void WINCMN_DrawGT4(WincmnGT4Param *param);
typedef struct WincmnF4Param { WincmnF4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnF4Param;
extern void WINCMN_DrawF4(WincmnF4Param *param);
/* code */
/* Updates the 2D prims of a window from its part list: position (centre of the window), brightness, alpha and priority. */
void WIN_Draw(WinDrawParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    WincmnFT4Param ft4;
    WincmnGT4Param gt4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    f4.unk1C = ft4.unk1C = g4.scale = gt4.scale = 1.0f;
    f4.bright = ft4.bright = g4.bright = gt4.bright = param->unk18;
    f4.alpha = ft4.alpha = g4.alpha = gt4.alpha = param->unk1C;
    f4.prio = ft4.prio = g4.prio = gt4.prio = param->unk20;
    f4.x = ft4.x = g4.x = gt4.x = param->unk8 + param->unk10 / 2;
    f4.y = ft4.y = g4.y = gt4.y = param->unkC + param->unk14 / 2;
    g4.offX = gt4.offX = -param->unk10 / 2;
    g4.offY = gt4.offY = -param->unk14 / 2;
    id = param->unk0;
    for (; i < param->unk4; i++, typeNo++, id++) {
        switch (param->unk38[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk24 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk28 + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        case 2:
            ft4.primId = id;
            ft4.data = (WincmnFT4Data *)param->unk2C + ft4Count;
            WINCMN_DrawFT4(&ft4);
            ft4Count++;
            break;
        case 3:
            gt4.primId = id;
            gt4.data = (WincmnGT4Data *)param->unk30 + gt4Count;
            gt4.tex = (WincmnGT4Tex *)param->unk34 + gt4.data->texNo;
            WINCMN_DrawGT4(&gt4);
            gt4Count++;
            break;
        }
    }
}
