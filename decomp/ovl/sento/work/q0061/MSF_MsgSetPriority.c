#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the draw priority of a message window, puts its cursor forms just above the frame, and returns the previous priority. */
u16 MSF_MsgSetPriority(s32 msg, u16 priority)
{
    MsfMsgContext *ctx;
    u16 old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    old = ctx->unk1D0;
    ctx->unk1D0 = priority;
    if (ctx->anim.type != -1) {
        ctx->anim.form->alpha = priority - 1;
        MSF_UpdateForm(ctx->anim.form, 0x08000000);
    }
    if (ctx->pgcur.obj->parts != 0) {
        ((MsfForm *)ctx->pgcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x08000000);
    }
    if (ctx->edcur.obj->parts != 0) {
        ((MsfForm *)ctx->edcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x08000000);
    }
    if (ctx->slcur.obj->parts != 0) {
        ((MsfForm *)ctx->slcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x08000000);
    }
    return old;
}
