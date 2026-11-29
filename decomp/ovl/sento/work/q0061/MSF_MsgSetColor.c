#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern MsfColor D_005CCD28;
/* code */
/* Sets the text color of a message window and returns the previous one (a default color if the window is not in use). */
MsfColor MSF_MsgSetColor(s32 msg, MsfColor color)
{
    MsfMsgContext *ctx;
    MsfColor old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return D_005CCD28;
    }
    old = ctx->color;
    ctx->color = color;
    return old;
}
