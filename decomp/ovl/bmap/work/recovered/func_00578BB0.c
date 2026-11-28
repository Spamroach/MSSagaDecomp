#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; s32 (*callback)(s32 msg, s32 phase, s32 result); MsfForm *form; MsfForm local; u16 unk1C; u16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[4]; s8 type; u8 pad5; s8 phase; u8 pad7[9]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgTable { u32 magic; u16 count; u16 width; u8 data[4]; } MsfMsgTable;
typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, u16 code, s32 index, char **str);
typedef struct MsfMsgContext { s32 msg; s32 camera; MsfMsgTable *tables[4]; s32 tableCount; MsfInsertCallBack insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); u8 pad24[8]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; s16 unk50; s8 unk52; u8 unk53; f32 fade; s32 unk58[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; u8 pad8D[0xB]; u16 lineHeight; u8 pad9A[2]; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; u8 padAE[0x50]; s16 unkFE; s16 unk100; u8 pad102[2]; s32 unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; u8 pad118[0x6C]; s32 unk184; s16 status; s16 busy; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x22]; u8 unk1D0; u8 pad1D1[3]; u16 unk1D4; u8 pad1D6[0xE]; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern s32 MSM_AttrForm(MsfForm *form, u32 attr);
extern s32 MSF_UpdateForm(MsfForm *form, u32 flags);
extern s32 MSF_Update2D(MsfFormElem *elem, u32 flags);
extern s32 MSF_MsgOff(s32 msg);
extern s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height);
extern s32 func_005776A0(MsfMsgContext *ctx, s32 text, s32 count, s32 *lines, s32 *font, s32 *width, s32 *end);
extern void func_00578BB0(MsfMsgContext *ctx);
extern s32 func_005791A0(MsfMsgContext *ctx, s32 flag);
extern s32 func_0056AC28(MsfMsgContext *ctx);
extern void func_0056AFF8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
extern void func_0056B0A8(MsfMsgContext *ctx, B3d2DDrawPrim *prim);
/* code */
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
    if (!(ctx->unk184 & 0x20000000)) {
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
    if (ctx->status == 1 && (trig & ctx->trigger[2]) && (s32)speed < ctx->unk88 - ctx->unk8A
        && ctx->unkA4 == 0 && ctx->unk52 == 0 && !(ctx->flags & 0x800000)) {
        ctx->flags |= 0x800000;
        ctx->unk100 = ctx->unk88;
        ctx->unkA0 = ctx->unk9C;
    }
    if ((ctx->unk184 & 0x100000) && (ctx->flags & 0x6000)) {
        locked = 1;
        repeat = 0;
        trig = 0;
    }
    if ((ctx->flags & 0x2800) == 0x800) {
        ctx->flags &= ~0x800;
        if (ctx->unk184 & 0x400000) {
            goto stop;
        }
        if (ctx->anim.state != -1) {
            ctx->flags |= 0x200;
            return;
        }
        goto off;
    }
    if (ctx->status == 2) {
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
            if (!(ctx->unk184 & 0x400)) {
                SNDDRV_StartSound(0x13C);
            }
        }
        if (ctx->unk184 & 0x400000) {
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
        ctx->status = 0;
        ctx->busy = 3;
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
            if (!(ctx->unk184 & 0x400)) {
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
        ctx->busy = 0;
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
            if (!(ctx->unk184 & 0x400)) {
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
            if (!(ctx->unk184 & 0x400)) {
                SNDDRV_StartSound(0xFD);
            }
            if (ctx->selectCallBack != 0) {
                ctx->selectCallBack(ctx->msg, ctx->text, ctx->unk8C);
            }
            ctx->unk52 = 0;
            ctx->flags |= 0x20000040;
            ctx->busy = 0;
            if (count >= ctx->unk46) {
                ctx->flags |= 0x100000;
            } else if (func_005776A0(ctx, ctx->unk104, 0xFD, 0, 0, 0, 0) == 0
                       || func_005776A0(ctx, ctx->unk104, 0xFF, 0, 0, 0, 0) == 0) {
                ctx->flags |= 0x100000;
            }
            ctx->slcur.phase = 0;
            if (ctx->slcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
                MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
            }
        }
    }
}
