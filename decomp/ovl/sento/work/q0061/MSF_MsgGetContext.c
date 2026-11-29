#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the context of a message window, or NULL if the id is out of range or the window is not in use. */
MsfMsgContext *MSF_MsgGetContext(s32 msg)
{
    MsfMsgContext *ctx;

    if ((u32)msg >= 2) {
        return 0;
    }
    ctx = &D_0059E098.ctx[msg];
    if (ctx->msg < 0) {
        return 0;
    }
    return ctx;
}
