#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Shared message structs with the input/animation state (phases, callbacks, marks, cursor work) named. */
typedef struct MsfMsgAnim { s8 state; s8 unk1; s8 phase; u8 pad3; void *callback; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; s8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgMark { s16 pos; s16 wait; } MsfMsgMark;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); void (*soundCallBack)(s32 msg, s32 text, u16 code, s32 on); void (*pakCallBack)(s32 msg, s32 text, u8 code); u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u16 unk50; s8 unk52; s8 unk53; f32 fade; f32 speedStack[4]; s16 unk68; u8 pad6A[2]; f32 curSpeed; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; s8 unk8D[9]; u16 fontW; u16 lineHeight; u16 fontWAS; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; MsfMsgMark marks[20]; s16 markCount; s16 unk100; u8 pad102[2]; u8 *unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; union { char colorTag[0x10]; struct { char pad118[4]; char spkTag[8]; }; }; char savedText[0x3B]; char colorTag2[0x10]; u8 pad173[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; s16 unk1AC; u8 pad1AE[0x1A]; u8 font; u8 pad1C9[3]; s8 spaceX; s8 spaceY; u8 tabSize; u8 pad1CF; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
/* code */
/* Open animation of a message window: places the window form (aligned in its region) and fades/slides it in; returns 1 when done. */
s32 func_00579238(MsfMsgContext *ctx)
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
            anim->unk1C += ctx->offsetX * 2;
            anim->unk1E += ctx->offsetY * 2;
            if (ctx->regionFlag != 0) {
                dx = 0;
                dy = 0;
                restW = ctx->unk1A8 + ctx->offsetX * 2 - anim->unk1C;
                restH = ctx->unk1AA + ctx->offsetY * 2 - anim->unk1E;
                if (ctx->regionFlag & 0x4000) {
                    dx = restW;
                } else if (ctx->regionFlag & 0x2000) {
                    dx = restW / 2;
                }
                if (ctx->regionFlag & 0x400) {
                    dy = ctx->unk1AA + ctx->offsetY * 2 - ctx->regionH / 3;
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
            anim->unk1C = ctx->unk1A8 + ctx->offsetX * 2;
            anim->unk1E = ctx->unk1AA + ctx->offsetY * 2;
        }
        anim->fade = 1.0f;
        for (i = 0; i < 4; i++) {
            anim->form->elems->colors[i].a = anim->form->parts->color.a;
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
