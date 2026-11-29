#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Resets the text output state of a message context; `reset` also restarts speed, fade and timers. */
void func_005677D8(MsfMsgContext *ctx, s32 reset)
{
    s32 i;

    ctx->unk1AC = 0;
    ctx->flags &= 0xC2000080;
    ctx->unk50 = 0;
    ctx->unk52 = 0;
    if (reset) {
        ctx->speed = ctx->unk6C;
        ctx->flags &= ~0x80;
        ctx->fade = ctx->fadeIn;
        ctx->unk53 = 0;
        ctx->unk78 = 0;
        for (i = 3; i >= 0; i--) {
            ctx->speedStack[i] = 0;
        }
        ctx->unk68 = 0;
    }
    ctx->unk48 = 0;
    if (ctx->speed < 1.0f) {
        ctx->unk48 = 1.0f;
    }
    ctx->unk84 = -1;
    ctx->unk88 = 0;
    ctx->unk100 = 0;
    ctx->unk9C = 0;
    ctx->unk9E = 0;
    ctx->unkA0 = 0;
    ctx->unkA2 = 0;
    ctx->markCount = 0;
    ctx->unk8C = 0;
    ctx->unkA8 = 0;
}
