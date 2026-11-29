#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00567440(MsfMsgContext *ctx);
extern void func_005677D8(MsfMsgContext *ctx, s32 reset);
/* code */
/* Starts the text of a message window: finds it, resets the output state and aligns the window in its region. */
void func_00567440(MsfMsgContext *ctx)
{
    s16 size[2];
    s16 height;
    s16 x;
    s16 y;

    ctx->textTop = ctx->textPtr = (u8 *)func_005676A8(ctx);
    if (ctx->textTop == NULL) {
        ctx->flags &= 0x7FFFFFFF;
        ctx->unk18A = 3;
        ctx->unk188 = 0;
        return;
    }
    ctx->unkA4 = 0;
    ctx->unk108 = 0;
    ctx->unk110 = 0;
    ctx->unk10C = 0;
    ctx->unk112 = 0;
    func_005677D8(ctx, 1);
    ctx->flags |= 0x40000000;
    if (ctx->anim.type != -1 && (s32)ctx->attr >= 0 && MSM_AttrForm(ctx->anim.form, 1) != 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    ctx->anim.phase = 0;
    ctx->pgcur.phase = 0;
    ctx->edcur.phase = 0;
    ctx->slcur.phase = 0;
    if (!(ctx->flags & 0x02000000) && ctx->regionFlag != 0) {
        size[0] = ctx->unk1A8 + ctx->w * 2;
        height = ctx->unk1AA + ctx->h * 2;
        size[1] = height;
        x = ctx->regionX;
        y = ctx->regionY;
        if (ctx->anim.type == -1 || (s32)ctx->attr < 0) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
            size[0] += ctx->w * 2;
            size[1] += ctx->h * 2;
        }
        if (ctx->regionFlag & 0x4000) {
            x = x + ctx->regionW - size[0];
        } else if (ctx->regionFlag & 0x2000) {
            x += (ctx->regionW - size[0]) / 2;
        }
        if (ctx->regionFlag & 0x400) {
            y = y + ctx->regionH - size[1];
        } else if (ctx->regionFlag & 0x200) {
            y += (ctx->regionH - size[1]) / 2;
        }
        ctx->posX = x + ctx->w;
        ctx->posY = y + ctx->h;
        if (ctx->anim.type != -1) {
            ctx->anim.form->width = x;
            ctx->anim.form->height = y;
            MSF_UpdateForm(ctx->anim.form, 0x80000000);
        }
    }
}
