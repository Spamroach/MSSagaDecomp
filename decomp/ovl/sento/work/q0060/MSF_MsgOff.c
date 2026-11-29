#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Closes a message window at once and refreshes its four animation forms. */
s32 MSF_MsgOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = -1;
    ctx->unk18A = 3;
    ctx->flags = 0;
    ctx->unk188 = 0;
    if (ctx->anim.form->parts != NULL && MSM_AttrForm(ctx->anim.form, 1) == 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    if (ctx->pgcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->pgcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x10000000);
    }
    if (ctx->edcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->edcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x10000000);
    }
    if (ctx->slcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
    }
    return 1;
}
