#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 WINCMN_GetKetasu(s32 value);
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
/* code */
/* Shows a number in a row of digit prims, right-aligned in the field; the leading prims are hidden. */
void WINCMN_SetUVWH_NO_LeftShift(WinNoUvwh *table, s32 prim, s32 value, s32 digits)
{
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 ketasu;
    s32 i;
    s32 digit;
    s32 rest;

    ketasu = WINCMN_GetKetasu(value);
    for (i = 0, rest = value; i < ketasu; i++, rest /= 10) {
        digit = rest % 10;
        p = B3D_Get2DDrawPrim(prim + (digits - ketasu) + i);
        uv = &table[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = 0; i < digits - ketasu; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}
