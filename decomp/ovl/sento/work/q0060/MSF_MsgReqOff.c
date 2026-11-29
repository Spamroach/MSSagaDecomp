#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Requests closing a message window: animated if it has a window animation, else immediately. */
s32 MSF_MsgReqOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    if (ctx->anim.type != -1) {
        ctx->flags |= 0x200;
    } else {
        MSF_MsgOff(ctx->msg);
    }
    return 1;
}
