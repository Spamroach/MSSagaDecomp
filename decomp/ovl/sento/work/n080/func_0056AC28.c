#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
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
extern s32 func_00569090(MsfMsgContext *ctx, s32 text, s32 count, s32 *lines, s32 *font, s32 *width, s32 *end);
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
        if (ctx->unk184 & 0x800000) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, (s16 *)&anim->unk1C, (s16 *)&anim->unk1E);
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
                    if (ctx->regionY + ctx->regionH < anim->form->height + anim->unk1E + dy) {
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
            x = elem->unkC * fade + anim->unk1C * inv;
            y = elem->unk10 * fade + anim->unk1E * inv;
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
