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
/* Open animation of a message window: places the window form (aligned in its region) and fades/slides it in; returns 1 when done. */
s32 func_0056AC28(MsfMsgContext *ctx)
{
    MsfMsgAnim *anim = &ctx->anim;
    MsfFormElem *elem;
    s32 done = 1;
    s32 dx;
    s32 dy;
    s16 restW;
    s16 restH;
    s32 alpha;
    f32 fade;
    f32 inv;
    f32 x;
    f32 y;
    s32 i;

    switch (anim->phase) {
    case 0:
        if (ctx->flags & 0x02000000) {
            anim->fade = 0.0f;
            break;
        }
        if (ctx->attr & 0x800000) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &anim->unk1C, &anim->unk1E);
            anim->unk1C += ctx->w * 2;
            anim->unk1E += ctx->h * 2;
            if (ctx->regionFlag != 0) {
                dx = 0;
                dy = 0;
                restW = ctx->unk1A8 + ctx->w * 2 - anim->unk1C;
                restH = ctx->unk1AA + ctx->h * 2 - anim->unk1E;
                if (ctx->regionFlag & 0x4000) {
                    dx = restW;
                } else if (ctx->regionFlag & 0x2000) {
                    dx = restW / 2;
                }
                if (ctx->regionFlag & 0x400) {
                    dy = ctx->unk1AA + ctx->h * 2 - ctx->regionH / 3;
                    dy += 0xC;
                    if (ctx->regionY + ctx->regionH < anim->form->height + (u16)anim->unk1E + dy) {
                        dy = restH;
                    }
                } else if (ctx->regionFlag & 0x200) {
                    dy = restH / 2;
                }
                anim->form->width += dx;
                anim->form->height += dy;
                MSF_UpdateForm(anim->form, 0x80000000);
                ctx->posX += dx;
                ctx->posY += dy;
            }
        } else {
            anim->unk1C = ctx->unk1A8 + ctx->w * 2;
            anim->unk1E = ctx->unk1AA + ctx->h * 2;
        }
        anim->fade = 1.0f;
        for (i = 0; i < 4; i++) {
            anim->form->elems->colors[i].a = anim->form->parts->alpha;
        }
        anim->form->elems->unkC = 0;
        anim->form->elems->unk10 = 0;
    case 1:
        if (anim->fade != 0.0f) {
            elem = anim->form->elems;
            anim->fade -= 0.1f;
            if (anim->fade < 0.00001f) {
                anim->fade = 0.0f;
                ctx->flags |= 0x02000000;
            }
            fade = anim->fade;
            inv = 1.0f - fade;
            x = elem->unkC * fade + (u16)anim->unk1C * inv;
            y = elem->unk10 * fade + (u16)anim->unk1E * inv;
            elem->unk10 = y;
            elem->unkC = x;
            MSF_Update2D(elem, 0x80000000);
            if (anim->fade > 0.2f) {
                done = 0;
            }
        }
        break;
    case 2:
        alpha = anim->form->elems->colors[0].a;
        alpha -= 0x30;
        done = 0;
        if (alpha < 0) {
            alpha = 0;
            done = 1;
        }
        for (i = 0; i < 4; i++) {
            anim->form->elems->colors[i].a = alpha;
        }
        break;
    }
    return done;
}
