#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Shared message structs with the input/animation state (phases, callbacks, marks, cursor work) named. */
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; void *callback; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; s8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgMark { s16 pos; s16 wait; } MsfMsgMark;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); void (*soundCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*pakCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u16 unk50; s8 unk52; s8 unk53; f32 fade; f32 speedStack[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u16 fontW; u16 lineHeight; u16 fontWAS; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; s16 unk100; u8 pad102[2]; u8 *unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; char savedText[0x3B]; char colorTag2[0x10]; u8 pad173[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x1A]; u8 font; u8 pad1C9[3]; s8 spaceX; s8 spaceY; u8 tabSize; u8 pad1CF; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern s32 func_005791A0(MsfMsgContext *ctx, s32 flag);
/* code */
/* Per-frame input handling of a message window: skip/close, page advance and choice selection. */
void func_00578BB0(MsfMsgContext *ctx)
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
        if (ctx->anim.state != -1) {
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
        if (func_005791A0(ctx, 0x800) != 0) {
            return;
        }
        if (ctx->anim.state != -1) {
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
            if (func_005791A0(ctx, 0x400) == 1) {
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
            if (count >= ctx->unk46) {
                ctx->flags |= 0x100000;
            } else if (func_005776A0(ctx, (s32)ctx->unk104, 0xFD, 0, 0, 0, 0) == 0
                       || func_005776A0(ctx, (s32)ctx->unk104, 0xFF, 0, 0, 0, 0) == 0) {
                ctx->flags |= 0x100000;
            }
            ctx->slcur.phase = 0;
            if (ctx->slcur.type == 1 && MSM_AttrForm((Task *)ctx->slcur.obj, 1) == 0) {
                MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
            }
        }
    }
}
