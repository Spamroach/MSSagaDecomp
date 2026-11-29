#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfMsgAnim { s8 type; u8 unk1; s8 phase; u8 pad3; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; s8 phase; u8 pad7; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; void (*selectCallBack)(s32 msg, s32 text, s32 index); u8 pad24[8]; u32 flags; s32 text; u8 *textTop; u8 *textPtr; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; f32 unk48; f32 speed; s16 unk50; s8 unk52; u8 unk53; f32 fade; s32 unk58[4]; s16 unk68; u8 pad6A[2]; f32 unk6C; f32 fadeIn; f32 fadeOut; f32 unk78; s16 autoTrigger[2][2]; s16 unk84; s16 lineGap; s16 unk88; s16 unk8A; s8 unk8C; u8 pad8D[9]; u16 fontW; u16 fontH; u16 fontWAS; s16 unk9C; s16 unk9E; s16 unkA0; s16 unkA2; u8 *unkA4; u8 *unkA8; s16 unkAC; u8 padAE[0x50]; s16 unkFE; s16 unk100; u8 pad102[2]; u8 *unk104; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; s32 unk114; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[2]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x1C]; u8 font; u8 pad1C9[3]; u8 spaceX; u8 spaceY; u8 tabSize; u8 pad1CF; u8 unk1D0; u8 pad1D1[0x13]; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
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
