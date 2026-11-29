#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0056AC28(MsfMsgContext *ctx);
/* code */
/* Steps the open/close animation of a message window; returns 1 while its text may be output. */
s32 func_005678A0(MsfMsgContext *ctx)
{
    MsfMsgAnim *anim = &ctx->anim;
    s32 result = 1;

    if ((ctx->flags & 0x200) && anim->phase == 1) {
        anim->phase = 2;
    }
    if (anim->type != -1 && (s32)ctx->attr >= 0 && anim->unk1 == 0) {
        result = func_0056AC28(ctx);
    }
    if (anim->unk4 != NULL) {
        result = anim->unk4(ctx->msg, anim->phase, result);
    }
    if (anim->phase == 0) {
        anim->phase = 1;
    }
    if (result == 1 && (ctx->flags & 0x200)) {
        MSF_MsgOff(ctx->msg);
        result = 0;
    }
    return result;
}
