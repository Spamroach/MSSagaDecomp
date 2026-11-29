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
/* Starts closing a message window (fade-out) unless it is already closing; returns 1 when started. */
s32 func_0056AB90(MsfMsgContext *ctx, s32 flag)
{
    if ((ctx->attr & 0x4000) || ctx->unk78 != 0.0f) {
        if (!(ctx->flags & 0x6000)) {
            ctx->flags |= 0x2000 | flag;
            if (ctx->unk78 == 0.0f) {
                ctx->fade = ctx->fadeOut;
            } else {
                ctx->fade = ctx->unk78;
            }
            ctx->unk9C = 0;
            ctx->unk9E = 0;
            ctx->unkA0 = 0;
            ctx->unkA2 = 0;
            ctx->markCount = 0;
            ctx->unk84 = -1;
            return 1;
        }
    }
    return 0;
}
