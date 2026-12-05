#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfPgcurAnim { u8 pad0[6]; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
/* code */
/* Select cursor animation: pulses the alpha of the cursor form's vertex colors along a cosine wave. */
void func_00579770(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->slcur;
    MsfColor *colors;
    s32 alpha;
    s32 i;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.09817475f;
        cur->frame = 0;
    case 1:
        alpha = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            ((MsfForm *)cur->obj)->elems->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
}
