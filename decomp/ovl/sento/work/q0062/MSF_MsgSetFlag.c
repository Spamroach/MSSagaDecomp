#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets or clears option flags of message window `msg` (and the matching draw bits); returns the old flags. */
s32 MSF_MsgSetFlag(s32 msg, u32 flags, s32 on)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 old;
    s32 drawBits;

    if (ctx == 0) {
        return 0;
    }
    drawBits = (flags & 0x10000000) ? 0x1000 : 0;
    if (flags & 0x40000) {
        drawBits |= 0x6000;
    }
    old = ctx->attr;
    if (on) {
        ctx->attr = old | flags;
        ctx->unk1D4 |= drawBits;
    } else {
        ctx->attr = old & ~flags;
        ctx->unk1D4 &= ~drawBits;
    }
    return old;
}
