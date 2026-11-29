#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the camera of a message window, applies it to every sprite of its frame form, and returns the previous camera. */
s32 MSF_MsgSetCamera(s32 msg, s32 camera)
{
    MsfMsgContext *ctx;
    MsfForm *form;
    MsfFormElem *elem;
    s32 old;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    old = ctx->unk4;
    ctx->unk4 = camera;
    if (ctx->anim.type != -1) {
        form = ctx->anim.form;
        elem = form->elems;
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = camera;
        }
    }
    return old;
}
