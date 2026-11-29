#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the screen position of a message window (text position = frame position + offset) and moves its frame form there. */
s32 MSF_MsgSetPosition(s32 msg, s16 x, s16 y)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    ctx->posX = x + ctx->w;
    ctx->x = x;
    ctx->y = y;
    ctx->posY = y + ctx->h;
    if (ctx->anim.type != -1) {
        ctx->anim.form->width = x;
        ctx->anim.form->height = ctx->y;
        MSF_UpdateForm(ctx->anim.form, 0x80000000);
    }
    return 1;
}
