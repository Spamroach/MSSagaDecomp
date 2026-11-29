#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the display status of a message window (-1 if it does not exist). */
s32 MSF_MsgGetStatus(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return -1;
    }
    return ctx->unk188;
}
