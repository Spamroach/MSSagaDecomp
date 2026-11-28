#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnF4Data { B3dRGBA color; u8 pad4[8]; u8 prio; u8 padD[5]; } WincmnF4Data;
typedef struct WincmnG4Data { B3dRGBA colors[4]; s16 x; s16 y; s16 w; s16 h; u8 prio; u8 pad19[5]; } WincmnG4Data;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WincmnF4Param { WincmnF4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnF4Param;
typedef struct WincmnG4Param { WincmnG4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; s32 offX; s32 offY; f32 scale; } WincmnG4Param;
extern void WINCMN_DrawG4(WincmnG4Param *param);
extern u8 D_005CA020[];
extern void WINCMN_DrawF4(WincmnF4Param *param);
/* code */
/* Updates the eight prims of a title window: position (centre of the window), brightness, alpha and priority. */
void WIN_NormalDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 8; typeNo++, i++, id++) {
        switch (D_005CA020[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
}
