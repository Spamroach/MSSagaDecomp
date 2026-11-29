#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Stores the trigger-on value of message window `msg`; returns 0 if the window is not in use. */
s32 MSF_MsgTriggerOn(s32 msg, s32 triggers)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    ctx->unk114 = triggers;
    return 1;
}
