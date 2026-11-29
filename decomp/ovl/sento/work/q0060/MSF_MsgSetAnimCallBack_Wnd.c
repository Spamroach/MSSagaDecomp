#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 MSF_MsgSetAnimCallBack_Wnd(s32 msg, void *func);
/* code */
/* Sets the callback of a message's window animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Wnd(s32 msg, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx != NULL && ctx->anim.type != -1) {
        ctx->anim.unk4 = (s32)func;
        return 1;
    }
    return 0;
}
