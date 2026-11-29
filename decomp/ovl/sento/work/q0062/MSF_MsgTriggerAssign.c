#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_0059E198[9];
/* code */
/* Assigns the 9 trigger buttons of message window `msg`; null list or -1 entries take the defaults. */
s32 MSF_MsgTriggerAssign(s32 msg, u32 *triggers)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 i;

    if (ctx == 0) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        if (triggers == 0 || triggers[i] == 0xFFFFFFFF) {
            ctx->trigger[i] = D_0059E198[i];
        } else {
            ctx->trigger[i] = triggers[i];
        }
    }
    return 1;
}
