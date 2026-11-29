#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the text speed of a message window and returns the previous current speed. */
f32 MSF_MsgSetSpeed(s32 msg, f32 speed)
{
    MsfMsgContext *ctx;
    f32 old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0.0f;
    }
    old = ctx->unk6C;
    ctx->unk6C = speed;
    ctx->speed = speed;
    return old;
}
