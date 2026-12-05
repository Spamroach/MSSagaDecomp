#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern WinNoUvwh D_005C8D72[];
extern void func_005893F8(s32 prim, s32 value, s32 digits);
/* code */
/* Shows a number in a row of digit prims with the battle window's digit table; unused prims are hidden. */
void func_005893F8(s32 prim, s32 value, s32 digits)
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
        p = B3D_Get2DDrawPrim(prim + i);
        uv = &D_005C8D72[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = ketasu; i < digits; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}
