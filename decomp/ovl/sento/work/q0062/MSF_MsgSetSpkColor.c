#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the speaker color name inside the color tag of a message window (closed with '>'). */
s32 MSF_MsgSetSpkColor(s32 msg, char *name)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    strcpy(&ctx->colorTag[5], name);
    ctx->colorTag[0xB] = '>';
    return 1;
}
