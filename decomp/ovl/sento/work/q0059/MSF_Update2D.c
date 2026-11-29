#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
/* code */
/* Updates a 2D element's quad: position (0xC0000000), UVs (0x20000000), visibility toggle (0x10000000), flips (0x04000000). */
s32 MSF_Update2D(MsfFormElem *elem, u32 flags)
{
    u32 attr;
    f32 left;
    f32 top;

    if (flags & 0xC0000000) {
        attr = elem->flags;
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
        elem->sprite->u[0] = elem->sprite->u[3] = elem->unk1C;
        elem->sprite->u[1] = elem->sprite->u[2] = elem->unk1C + elem->unk24;
        elem->sprite->v[0] = elem->sprite->v[1] = elem->unk20;
        elem->sprite->v[3] = elem->sprite->v[2] = elem->unk20 + elem->unk28;
    }
    if (flags & 0x10000000) {
        elem->sprite->unk8 ^= 1;
        elem->flags ^= 1;
    }
    if (flags & 0x04000000) {
        if (elem->flags & 0x80000000) {
            u16 right = elem->sprite->u[1];
            u16 left = elem->sprite->u[0];
            elem->sprite->u[0] = elem->sprite->u[3] = right;
            elem->sprite->u[1] = elem->sprite->u[2] = left;
        }
        if (elem->flags & 0x40000000) {
            u16 bottom = elem->sprite->v[3];
            u16 top = elem->sprite->v[0];
            elem->sprite->v[0] = elem->sprite->v[1] = bottom;
            elem->sprite->v[3] = elem->sprite->v[2] = top;
        }
    }
    return 1;
}
