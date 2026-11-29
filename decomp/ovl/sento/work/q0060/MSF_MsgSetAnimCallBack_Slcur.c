#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 MSF_MsgSetAnimCallBack_Slcur(s32 id, void *func);
/* code */
/* Sets the callback of a message's select cursor animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Slcur(s32 id, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);

    if (ctx != NULL && ctx->slcur.type != -1) {
        ctx->slcur.unkC = (s32)func;
        return 1;
    }
    return 0;
}
