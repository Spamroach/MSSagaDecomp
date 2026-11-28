#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[0xC]; u8 unkC; u8 padD; u8 unkE; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[0x18]; MsfColor *colors; u8 pad30[4]; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { u8 pad0[8]; MsfForm *form; MsfForm local; u8 pad1C[4]; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { u8 pad0[4]; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { u8 pad0[0x10]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; u8 pad4[0x28]; u32 flags; s32 text; u8 pad34[0x170]; s16 posX; s16 posY; u8 pad1A8[0x28]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; u8 pad258[0x58]; } MsfMsgContext;
extern s32 D_0059CADC;
extern s16 D_0059CAE0;
extern MsfColor D_0059DE10[4];
extern void MSF_Update2D(MsfFormElem *elem, u32 flags);
extern s32 func_00555278(MsfMsgContext *ctx, s32 mode);
extern MsfMsgContext *MSF_MsgGetContext(s32 msg);
/* code */
/* Message animation callback of the event message window: runs the frame open/close animation, then lays out and fades the frame parts. */
s16 EVMF_MsgAnimCallBack(s32 msg, s32 mode, s32 result)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    f32 x;
    f32 y;
    s32 alpha;
    s32 i;
    s32 j;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (D_0059CADC == 0) {
        result = func_00555278(ctx, mode);
        D_0059CAE0 = result;
        return result;
    }
    anim = &ctx->anim;
    form = anim->form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (anim->fade != 0.0f) {
            for (j = 0; j < 4; j++) {
                elem->colors[j] = D_0059DE10[j];
            }
            elem++;
            for (i = 1; i < form->count; i++, elem++) {
                for (j = 0; j < 4; j++) {
                    elem->colors[j].a = 0;
                }
            }
        }
        break;
    case 1:
        x = elem->unkC;
        y = elem->unk10;
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            if (i == 1 || i == 2) {
                elem->unkC = x;
            }
            if (i == 3 || i == 4) {
                elem->unk10 = y - 4.0f;
            }
            if (i == 2) {
                elem->y = (y - 2.0f) + form->height;
            }
            if (i == 4) {
                elem->x = (x - 2.0f) + form->width;
            }
            if (i == 5 || i == 6) {
                elem->unkC = x - 4.0f;
            }
            if (i == 7 || i == 8) {
                elem->unk10 = y - 8.0f;
            }
            if (i == 6) {
                elem->y = (y - 4.0f) + form->height;
            }
            if (i == 8) {
                elem->x = (x - 4.0f) + form->width;
            }
            if (i == 10 || i == 12) {
                elem->x = (x - 32.0f) + form->width - 1.0f;
            }
            if (i == 11 || i == 12) {
                elem->y = (y - 32.0f) + form->height - 1.0f;
            }
            MSF_Update2D(elem, 0x80000000);
            alpha = form->parts[i].alpha * (1.0f - anim->fade * 0.5f);
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    case 2:
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            alpha = elem->colors[0].a;
            alpha -= 0x30;
            if (alpha < 0) {
                alpha = 0;
            }
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    }
    D_0059CAE0 = result;
    return result;
}
