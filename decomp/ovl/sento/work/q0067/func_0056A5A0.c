#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0056A5A0(MsfMsgContext *ctx);
extern s32 func_0056AB90(MsfMsgContext *ctx, s32 flag);
extern s32 func_0056AC28(MsfMsgContext *ctx);
extern void func_0056AFF8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
extern void func_0056B0A8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
/* code */
/* Per-frame input handling of a message window: skip/close, page advance and choice selection. */
void func_0056A5A0(MsfMsgContext *ctx)
{
    s32 locked = 0;
    s32 trig = sys_padTrig[0];
    s32 repeat = sys_padRepeat[0];
    f32 speed;
    s32 i;
    s32 mask;
    s32 count;
    s32 prevKey;
    s32 nextKey;

    speed = ctx->speed;
    if (ctx->flags & 0x400000) {
        speed *= 8.0f;
    }
    if ((ctx->flags & 0x10000000) && speed == 0.0f && !(ctx->flags & 0x01000000)) {
        ctx->flags |= 0x01000000;
        return;
    }
    if (!(ctx->attr & 0x20000000)) {
        repeat = 0;
        trig = 0;
    }
    for (i = 0; i < 9; i++) {
        mask = 1 << i;
        if (ctx->unk114 & mask) {
            trig |= ctx->trigger[i];
            repeat |= ctx->trigger[i];
        }
    }
    if (ctx->unk188 == 1 && (trig & ctx->trigger[2]) && (s32)speed < ctx->unk88 - ctx->unk8A
        && ctx->unkA4 == 0 && ctx->unk52 == 0 && !(ctx->flags & 0x800000)) {
        ctx->flags |= 0x800000;
        ctx->unk100 = ctx->unk88;
        ctx->unkA0 = ctx->unk9C;
    }
    if ((ctx->attr & 0x100000) && (ctx->flags & 0x6000)) {
        locked = 1;
        repeat = 0;
        trig = 0;
    }
    if ((ctx->flags & 0x2800) == 0x800) {
        ctx->flags &= ~0x800;
        if (ctx->attr & 0x400000) {
            goto stop;
        }
        if (ctx->anim.type != -1) {
            ctx->flags |= 0x200;
            return;
        }
        goto off;
    }
    if (ctx->unk188 == 2) {
        if (ctx->flags & 0x100000) {
            ctx->flags &= ~0x100000;
        } else {
            if (!locked && ctx->autoTrigger[1][1] != 0) {
                if (--ctx->autoTrigger[1][1] == 0) {
                    ctx->autoTrigger[1][1] = ctx->autoTrigger[1][0];
                    trig |= ctx->trigger[1];
                }
            }
            if (!(trig & ctx->trigger[1])) {
                goto page;
            }
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0x13C);
            }
        }
        if (ctx->attr & 0x400000) {
            goto stop;
        }
        if (func_0056AB90(ctx, 0x800) != 0) {
            return;
        }
        if (ctx->anim.type != -1) {
            ctx->flags |= 0x200;
            return;
        }
    off:
        MSF_MsgOff(ctx->msg);
        return;
    stop:
        ctx->unk188 = 0;
        ctx->unk18A = 3;
        return;
    }
page:
    if ((ctx->flags & 0x2400) == 0x400) {
        ctx->flags &= ~0x400;
        goto nextText;
    }
    if (ctx->unkA4 != 0) {
        if (ctx->flags & 0x08000000) {
            goto prevText;
        }
        if (ctx->flags & 0x100000) {
            ctx->flags &= ~0x100000;
        } else {
            if (!locked && ctx->autoTrigger[0][1] != 0) {
                if (--ctx->autoTrigger[0][1] == 0) {
                    ctx->autoTrigger[0][1] = ctx->autoTrigger[0][0];
                    trig |= ctx->trigger[0];
                }
            }
            if (!(trig & ctx->trigger[0])) {
                goto select;
            }
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0x13C);
            }
        }
        if (ctx->unk112 != 0) {
        prevText:
            ctx->flags = (ctx->flags & 0xEEFFFFFF) | 0x08000000;
            ctx->textPtr = ctx->unk108;
            ctx->unk88 -= ctx->unk110;
            ctx->unk48 -= ctx->unk10C;
            ctx->unk112--;
            ctx->unk108 = 0;
        } else {
            if (func_0056AB90(ctx, 0x400) == 1) {
                return;
            }
        nextText:
            ctx->unkA8 = ctx->textPtr;
            ctx->textPtr = ctx->unkA4;
            ctx->unk53++;
            ctx->flags |= 0x04000000;
        }
        ctx->unkA4 = 0;
        ctx->unk18A = 0;
        ctx->pgcur.phase = 0;
    }
select:
    if (ctx->unk52 != 0) {
        count = ctx->unk52 & 0x7F;
        if (ctx->unk52 < 0) {
            prevKey = ctx->trigger[4];
            nextKey = ctx->trigger[5];
        } else {
            prevKey = ctx->trigger[6];
            nextKey = ctx->trigger[7];
        }
        if (repeat & (prevKey | nextKey)) {
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0xFC);
            }
            if (repeat & prevKey) {
                ctx->unk8C += count - 1;
            } else {
                ctx->unk8C++;
            }
            ctx->unk8C %= count;
        }
        if (trig & ctx->trigger[8]) {
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0xFD);
            }
            if (ctx->selectCallBack != 0) {
                ctx->selectCallBack(ctx->msg, ctx->text, ctx->unk8C);
            }
            ctx->unk52 = 0;
            ctx->flags |= 0x20000040;
            ctx->unk18A = 0;
            if (count >= ctx->lines) {
                ctx->flags |= 0x100000;
            } else if (func_00569090(ctx, ctx->unk104, 0xFD, 0, 0, 0, 0) == 0
                       || func_00569090(ctx, ctx->unk104, 0xFF, 0, 0, 0, 0) == 0) {
                ctx->flags |= 0x100000;
            }
            ctx->slcur.phase = 0;
            if (ctx->slcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
                MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
            }
        }
    }
}
