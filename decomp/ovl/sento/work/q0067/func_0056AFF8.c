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
/* Page cursor animation: bobs the cursor prim up and down along a sine wave. */
void func_0056AFF8(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->pgcur;

    switch (cur->phase) {
    case 0:
        cur->amp = 2;
        cur->speed = 0.1963495f;
        cur->frame = 0;
    case 1:
        prim->y += cur->amp * sinf(cur->speed * cur->frame++);
        break;
    case 2:
        break;
    }
}
