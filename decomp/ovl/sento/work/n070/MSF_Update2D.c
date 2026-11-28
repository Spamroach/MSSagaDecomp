#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfUV { s32 u; s32 v; s32 w; s32 h; } MsfUV;
typedef struct MsfPartTex { s32 texture; void *image; MsfUV uv; } MsfPartTex;
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; MsfColor color; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 padD; u8 unkE; u8 padF[0x49]; u16 u[4]; u16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 texture; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; MsfUV uv; MsfColor *colors; u32 attr; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
extern MsfColor D_0059E088[];
extern s32 func_00565888(MsfFormElem *elem, s32 type, s32 prio, s32 texture, u16 width, u16 height, MsfColor *colors, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DColWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor color, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Update2D(MsfFormElem *elem, u32 flags);
extern s32 MSF_Remove2D(MsfFormElem *elem, s32 freeTexture);
/* code */
/* Updates a 2D element's quad: position (0xC0000000), UVs (0x20000000), visibility toggle (0x10000000), flips (0x04000000). */
s32 MSF_Update2D(MsfFormElem *elem, u32 flags)
{
    u32 attr;
    f32 left;
    f32 top;

    if (flags & 0xC0000000) {
        attr = elem->attr;
        if (attr & 0x6000) {
            if (attr & 0x4000) {
                elem->originX = elem->unkC;
                if (attr & 0x2000) {
                    elem->originY = elem->unk10 * 0.5f;
                }
            } else {
                elem->originX = elem->unkC * 0.5f;
                elem->originY = elem->unk10 * 0.5f;
            }
        }
        left = elem->x - elem->originX;
        top = elem->y - elem->originY;
        elem->sprite->x[0] = elem->sprite->x[3] = left;
        elem->sprite->x[1] = elem->sprite->x[2] = left + elem->unkC;
        elem->sprite->y[0] = elem->sprite->y[1] = top;
        elem->sprite->y[3] = elem->sprite->y[2] = top + elem->unk10;
    }
    if (flags & 0x20000000) {
        elem->sprite->u[0] = elem->sprite->u[3] = elem->uv.u;
        elem->sprite->u[1] = elem->sprite->u[2] = elem->uv.u + elem->uv.w;
        elem->sprite->v[0] = elem->sprite->v[1] = elem->uv.v;
        elem->sprite->v[3] = elem->sprite->v[2] = elem->uv.v + elem->uv.h;
    }
    if (flags & 0x10000000) {
        elem->sprite->unk8 ^= 1;
        elem->attr ^= 1;
    }
    if (flags & 0x04000000) {
        if (elem->attr & 0x80000000) {
            u16 right = elem->sprite->u[1];
            u16 left = elem->sprite->u[0];
            elem->sprite->u[0] = elem->sprite->u[3] = right;
            elem->sprite->u[1] = elem->sprite->u[2] = left;
        }
        if (elem->attr & 0x40000000) {
            u16 bottom = elem->sprite->v[3];
            u16 top = elem->sprite->v[0];
            elem->sprite->v[0] = elem->sprite->v[1] = bottom;
            elem->sprite->v[3] = elem->sprite->v[2] = top;
        }
    }
    return 1;
}
