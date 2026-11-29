#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the display region of message window `msg`. */
s32 MSF_MsgSetRegion(s32 msg, s16 x, s16 y, s16 w, s16 h)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return 0;
    }
    ctx->regionX = x;
    ctx->regionY = y;
    ctx->regionW = w;
    ctx->regionH = h;
    return 1;
}
