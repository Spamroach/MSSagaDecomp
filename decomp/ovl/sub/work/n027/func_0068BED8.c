#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern WinNoUvwh D_006A6F68[];
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
extern s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst);
/* code */
/* Sets the two status icons of a party panel entry from the member's MS and pilot status ailments. */
void func_0068BED8(u8 no, s32 prim)
{
    s8 msJyotai[6];
    s8 charJyotai[6];
    s32 iconPrim[2];
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;

    if (no < 3) {
        iconPrim[0] = prim + 0x29;
        iconPrim[1] = prim + 0x2A;
    } else {
        iconPrim[0] = prim + 0x2A;
        iconPrim[1] = prim + 0x2B;
    }
    if (Naibu_GetMsJyotaiIjyo(no, msJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
    }
    if (Naibu_GetCharJyotaiIjyo(no, charJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
    }
    if (msJyotai[0] != 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        p->unk8 &= ~1;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] == 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] != 0 && charJyotai[0] != -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p->unk8 &= ~1;
    }
}
