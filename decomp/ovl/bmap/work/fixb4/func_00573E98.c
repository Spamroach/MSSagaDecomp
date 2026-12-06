#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; MsfColor colors[4]; u8 pad28[0x30]; u16 u[4]; u16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MsfSprite;
/* code */
/* Sets up a textured 2D quad prim at (x, y) of size w x h and fills a form element for it; returns 1 on success. */
s32 func_00573E98(MsfFormElem *elem, s32 primId, s32 type, s32 texture, u16 w, u16 h, MsfColor *colors, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfSprite *prim;
    f32 fx;
    f32 fy;
    f32 fw;
    f32 fh;
    s32 i;

    prim = (MsfSprite *)B3D_Get2DDrawPrim(primId);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = type;
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->texture = texture;
    prim->unkF = 3;
    fx = x;
    fy = y;
    fw = w;
    fh = h;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->unkE = alpha;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->x[0] = prim->x[3] = fx;
    prim->y[0] = prim->y[1] = fy;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[3] = prim->y[2] = y + h;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 65535.0f;
    B3D_Link2DDrawPrim(primId);
    memset(elem, 0, sizeof(MsfFormElem));
    elem->x = fx;
    elem->y = fy;
    elem->unkC = fw;
    elem->unk10 = fh;
    elem->sprite = prim;
    if (uv == NULL) {
        elem->uv.w = w;
        elem->uv.h = h;
        elem->uv.v = 0;
        elem->uv.u = 0;
    } else {
        elem->uv.u = uv->u;
        elem->uv.v = uv->v;
        elem->uv.w = uv->w;
        elem->uv.h = uv->h;
        elem->unkC = uv->w;
        elem->unk10 = uv->h;
        MSF_Update2D(elem, 0xA0000000);
    }
    elem->colors = prim->colors;
    elem->attr |= attr;
    if (attr & 0x8000) {
        prim->unkF = 0;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    }
    if (elem->attr & 0x6000) {
        MSF_Update2D(elem, 0x40000000);
    }
    if (attr & 1) {
        elem->sprite->unk8 ^= 1;
    }
    if (elem->attr & 0xC0000000) {
        MSF_Update2D(elem, 0x04000000);
    }
    if (elem->attr & 0x20000000) {
        elem->sprite->unkD = 3;
    }
    return 1;
}
