#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 when the message window is idle (its animation finished or not running). */
s32 MSF_MsgGetWndStatus(s32 msg)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *wnd;

    /* the original takes the window's address before the context is fetched (uses a stale register) */
    wnd = &ctx->anim;
    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (wnd->type != -1 && (s32)ctx->attr >= 0 && (s8)wnd->unk1 == 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    if (wnd->unk4 != 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    return 1;
}
