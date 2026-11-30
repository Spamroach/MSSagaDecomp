#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefAlphaFade { u8 pad0[4]; f32 elapsed; u8 pad8[4]; u8 from; u8 to; u16 time; f32 step; u8 pad14[4]; s32 flags; } SefAlphaFade;
extern SefAlphaFade D_005FFFF8[50];
/* code */
/* Advances an alpha-fade slot: sets the model material's (or 2D prim's) alpha along the fade; returns 1 when the fade is over. */
s32 func_00577A60(s8 slot, SefModel *model, u8 material)
{
    SefAlphaFade *fade = &D_005FFFF8[slot];
    B3d2DDrawPrim *prim;
    f32 alpha;

    if (fade->elapsed == 0.0f) {
        if (fade->flags & 2) {
            prim = B3D_Get2DDrawPrim(model->handle);
            alpha = fade->from;
            prim->color.a = prim->pad1C[3] = prim->pad1C[7] = prim->pad1C[0xB] = alpha;
        } else {
            B3D_ModelSetMaterialAlpha(fade->from, model->handle, material);
        }
    }
    if (fade->time == 0) {
        if (fade->flags & 2) {
            prim = B3D_Get2DDrawPrim(model->handle);
            alpha = fade->to;
            prim->color.a = prim->pad1C[3] = prim->pad1C[7] = prim->pad1C[0xB] = alpha;
        } else {
            B3D_ModelSetMaterialAlpha(fade->to, model->handle, material);
        }
        fade->flags &= ~1;
        return 1;
    }
    if (fade->flags & 2) {
        prim = B3D_Get2DDrawPrim(model->handle);
        prim->color.a = prim->color.a + fade->step * sesPlaySpeed;
        prim->pad1C[3] = prim->pad1C[3] + fade->step * sesPlaySpeed;
        prim->pad1C[7] = prim->pad1C[7] + fade->step * sesPlaySpeed;
        prim->pad1C[0xB] = prim->pad1C[0xB] + fade->step * sesPlaySpeed;
    } else {
        B3D_ModelSetMaterialAlpha(fade->from + fade->step * fade->elapsed, model->handle, material);
    }
    fade->elapsed += sesPlaySpeed;
    fade->time -= sesPlaySpeed;
    return 0;
}
