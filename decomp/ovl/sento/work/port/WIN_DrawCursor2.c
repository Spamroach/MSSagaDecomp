#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WinG4Def { B3dRGBA colors[4]; s16 x; s16 y; s16 w; s16 h; s16 prio; s16 flags; u8 unk1C; u8 unk1D; } WinG4Def;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
/* code */
/* Places the cursor of a two-column list on the selected cell and pulses its corner colours with the 64-frame cursor animation. */
void WIN_DrawCursor2(WinCursorParam *param)
{
    WinG4Def *def = (WinG4Def *)param->unk24;
    s32 left = param->x + def->x + (param->cursor & 1) * (def->w + 8);
    s32 top = param->y + def->y + param->cursor / 2 * param->lineHeight;
    u8 alpha = param->alpha;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->prim);

    quad->x[0] = left;
    quad->y[0] = top;
    quad->x[1] = left + def->w;
    quad->y[1] = top;
    quad->x[2] = quad->x[1];
    quad->y[2] = top + def->h;
    quad->x[3] = left;
    quad->y[3] = quad->y[2];
    if (param->anim < 32) {
        quad->colors[0].r = def->colors[0].r * param->anim / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * param->anim / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * param->anim / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * param->anim / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * param->anim / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * param->anim / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * param->anim / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * param->anim / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * param->anim / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * param->anim / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * param->anim / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * param->anim / 32 * alpha / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * (64 - param->anim) / 32 * alpha / 255;
    }
}
