#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the fade-in or fade-out time of message window `msg` (0 turns that fade off). */
s32 MSF_MsgSetFade(s32 msg, s32 fadeIn, f32 time)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return 0;
    }
    if (fadeIn) {
        ctx->fadeIn = time;
        if (time != 0.0f) {
            ctx->attr |= 0x8000;
        } else {
            ctx->attr &= 0xFFFF7FFF;
        }
    } else {
        ctx->fadeOut = time;
        if (time != 0.0f) {
            ctx->attr |= 0x4000;
        } else {
            ctx->attr &= 0xFFFFBFFF;
        }
    }
    return 1;
}
