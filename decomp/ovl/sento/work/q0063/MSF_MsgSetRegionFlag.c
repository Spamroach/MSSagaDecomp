#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets how message window `msg` aligns inside its region; 0 puts it back at its base position. */
s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0 || ctx->regionW == 0 || ctx->regionH == 0) {
        return 0;
    }
    ctx->regionFlag = flag;
    if (flag == 0) {
        MSF_MsgSetPosition(msg, ctx->x, ctx->y);
    }
    return 1;
}
