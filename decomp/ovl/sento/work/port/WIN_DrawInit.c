#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnTexRect { s16 texNo; u16 u; u16 v; u16 w; u16 h; } WincmnTexRect;
typedef struct WincmnLinkFT4 { B3dRGBA color; s16 unk4; s16 x; s16 y; s16 unkA; u16 unkC; u8 unkE; u8 unkF; } WincmnLinkFT4;
extern void WINCMN_drawLinkFT4(WincmnTexRect *tex, WincmnLinkFT4 *param, s32 id, s32 offsetX, s32 offsetY);
extern s32 win_camH;
typedef struct WincmnLinkF4 { B3dRGBA color; s16 x; s16 y; u16 w; u16 h; s16 unkC; u16 unkE; u8 unk10; u8 unk11; } WincmnLinkF4;
extern void WINCMN_drawLinkF4(WincmnLinkF4 *param, s32 id, s32 offsetX, s32 offsetY);
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
typedef struct WincmnLinkGT4 { B3dRGBA color[4]; u8 pad10[8]; u16 unk18; u8 unk1A; u8 unk1B; } WincmnLinkGT4;
extern void WINCMN_drawLinkGT4(WincmnTexRect *tex, WincmnLinkGT4 *param, s32 id);
typedef struct WincmnLinkG4 { B3dRGBA color[4]; s16 x; s16 y; u16 w; u16 h; s16 unk18; u16 unk1A; u8 unk1C; u8 unk1D; } WincmnLinkG4;
extern void WINCMN_drawLinkG4(WincmnLinkG4 *param, s32 id);
/* code */
/* Creates the 2D prims of a window from its part list (flat, gouraud, textured, gouraud textured), on the window's camera. */
void WIN_DrawInit(WinDrawInitParam *param)
{
    s32 oldCamera;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;
    WincmnLinkFT4 *ft4;
    WincmnLinkGT4 *gt4;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    oldCamera = win_camH;
    win_camH = param->unk0;
    id = param->unk4;
    for (; i < param->unk10; i++, typeNo++, id++) {
        switch (param->unk14[typeNo]) {
        case 0:
            WINCMN_drawLinkF4((WincmnLinkF4 *)param->unk1C + f4Count, id, -param->unk8 / 2, -param->unkC / 2);
            f4Count++;
            break;
        case 1:
            WINCMN_drawLinkG4((WincmnLinkG4 *)param->unk20 + g4Count, id);
            g4Count++;
            break;
        case 2:
            ft4 = (WincmnLinkFT4 *)param->unk24 + ft4Count;
            WINCMN_drawLinkFT4((WincmnTexRect *)param->unk18 + ft4->unk4, ft4, id, -param->unk8 / 2, -param->unkC / 2);
            ft4Count++;
            break;
        case 3:
            gt4 = (WincmnLinkGT4 *)param->unk28 + gt4Count;
            WINCMN_drawLinkGT4((WincmnTexRect *)param->unk18 + *(s16 *)&gt4->pad10[0], gt4, id);
            gt4Count++;
            break;
        }
    }
    win_camH = oldCamera;
}
