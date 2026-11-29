#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns trigger button `index` of message window `msg`, or 0. */
s32 MSF_MsgGetTrigger(s32 msg, u32 index)
{
    MsfMsgContext *ctx;

    if (index < 9) {
        ctx = MSF_MsgGetContext(msg);
        if (ctx != 0) {
            return ctx->trigger[index];
        }
    }
    return 0;
}
