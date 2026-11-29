#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the busy state of a shown message window (3 when not shown, -1 if it does not exist). */
s32 MSF_MsgGeBusy(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    if (ctx->unk188 != 1) {
        return 3;
    }
    return ctx->unk18A;
}
