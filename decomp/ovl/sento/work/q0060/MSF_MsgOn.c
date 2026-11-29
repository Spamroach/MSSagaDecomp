#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Starts showing message text number `text` in a message window. */
s32 MSF_MsgOn(s32 msg, s32 text)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = text;
    ctx->flags |= 0x80000000;
    ctx->unk188 = 1;
    ctx->unk18A = 0;
    return 1;
}
