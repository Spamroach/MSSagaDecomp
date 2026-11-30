#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern WincmnLinkG4 D_005C7950[4][4];
extern s32 D_005C7FE8[];
/* code */
/* Places the cursor of two-column selection list `work` on the selected cell and pulses its colours. */
void func_00581AE0(SellistWork *work)
{
    s32 x = work->x;
    s32 y = work->y;
    WincmnLinkG4 *def = &D_005C7950[work->id][3];
    u8 alpha = work->unkE * 127 / 4 - 128;
    s32 left = x + def->x + (work->cursor & 1) * ((s16)def->w + 8);
    s32 top = y + def->y + work->cursor / 2 * 24;
    s32 centerX = x + (s16)work->w / 2;
    s32 centerY = y + (s16)work->h / 2;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 0xB);

    quad->x[0] = (f32)centerX + (f32)(left - centerX);
    quad->y[0] = (f32)centerY + (f32)(top - centerY);
    quad->x[2] = quad->x[1] = (f32)centerX + (f32)(left + (s16)def->w - centerX);
    quad->y[1] = quad->y[0];
    quad->y[3] = quad->y[2] = (f32)centerY + (f32)(top + (s16)def->h - centerY);
    quad->x[3] = quad->x[0];
    WIN_CursorAnim(D_005C7FE8[work->id] + 0xB, def->color, work->unkC, alpha);
}
