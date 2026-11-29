#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0056A5A0(MsfMsgContext *ctx);
extern s32 func_0056AB90(MsfMsgContext *ctx, s32 flag);
extern s32 func_0056AC28(MsfMsgContext *ctx);
extern void func_0056AFF8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
extern void func_0056B0A8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
/* code */
/* End cursor animation: pulses the cursor prim's alpha along a cosine wave. */
void func_0056B0A8(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->edcur;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.1963495f;
        cur->frame = 0;
    case 1:
        prim->color.a = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        break;
    case 2:
        break;
    }
}
