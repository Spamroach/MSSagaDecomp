#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the text area of a message window (offset inside the frame, width, line count); negative values leave a setting unchanged. */
s32 MSF_MsgSetOffset(s32 msg, s16 x, s16 y, s16 w, s16 h)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (x >= 0) {
        ctx->w = x;
    }
    if (y >= 0) {
        ctx->h = y;
    }
    if (w >= 0) {
        ctx->unkAC = w * 2;
    }
    if (h >= 0) {
        ctx->lines = h;
    }
    return 1;
}
