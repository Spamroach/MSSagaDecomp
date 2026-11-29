#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 MSF_MsgSetAnimCallBack_Edcur(s32 id, void *func);
/* code */
/* Sets the callback of a message's end cursor animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Edcur(s32 id, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);

    if (ctx != NULL && ctx->edcur.type != -1) {
        ctx->edcur.unkC = (s32)func;
        return 1;
    }
    return 0;
}
