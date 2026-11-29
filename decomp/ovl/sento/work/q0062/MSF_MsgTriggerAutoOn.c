#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the auto-trigger time of the triggers selected by `mask` in message window `msg`. */
s32 MSF_MsgTriggerAutoOn(s32 msg, s32 mask, s16 frames)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 i;

    if (ctx == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((u32)mask & (1 << i)) {
            ctx->autoTrigger[i][0] = frames;
            ctx->autoTrigger[i][1] = frames;
        }
    }
    return 1;
}
