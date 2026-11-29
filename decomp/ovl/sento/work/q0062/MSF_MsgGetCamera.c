#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the camera of message window `msg`, or -1 if it is not in use. */
s32 MSF_MsgGetCamera(s32 msg)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return -1;
    }
    return ctx->unk4;
}
