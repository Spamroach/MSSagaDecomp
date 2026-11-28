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
extern u8 D_005EC3E0[];
extern s32 MSM_AttrForm(MsfForm *form, s32 attr);
extern void MSF_UpdateForm(MsfForm *form, u32 flags);
extern void func_00555590(MsfMsgContext *ctx, s32 centerX, s32 setY);
extern s32 func_00555278(MsfMsgContext *ctx, s32 mode);
/* code */
/* Animation of the event message window frame: fade in (mode 0/1) or fade out (mode 2); returns 1 while still busy. */
s32 func_00555278(MsfMsgContext *ctx, s32 mode)
{
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    s32 busy;
    s32 alpha;
    s32 i;
    s32 j;

    anim = &ctx->anim;
    form = (MsfForm *)D_005EC3E0;
    busy = 1;
    anim->form = form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (ctx->flags & 0x2000000) {
            func_00555590(ctx, 1, 1);
            anim->fade = 0.0f;
            break;
        }
        if (MSM_AttrForm(form, 1)) {
            MSF_UpdateForm(anim->form, 0x10000000);
        }
        anim->fade = 1.0f;
        func_00555590(ctx, 1, 1);
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = anim->local.elems->sprite->unkC;
            elem->sprite->unkE = ctx->unk1D0;
        }
        elem = form->elems;
        busy = 0;
    case 1:
        if (anim->fade != 0.0f) {
            anim->fade -= 0.1f;
            if (anim->fade < 0.00001f) {
                anim->fade = 0.0f;
                ctx->flags |= 0x2000000;
            }
            for (i = 0; i < form->count; i++, elem++) {
                alpha = form->parts[i].alpha * (1.0f - anim->fade);
                for (j = 0; j < 4; j++) {
                    if (i == 0 && j < 2) {
                        elem->colors[j].a = 0;
                    } else {
                        elem->colors[j].a = alpha;
                    }
                }
            }
        }
        if (anim->fade > 0.2f) {
            busy = 0;
        }
        break;
    case 2:
        busy = 0;
        for (i = 0; i < form->count; i++, elem++) {
            alpha = elem->colors[3].a;
            alpha -= 0x20;
            if (alpha < 0) {
                alpha = 0;
                busy = 1;
            }
            for (j = 0; j < 4; j++) {
                if (i == 0 && j < 2) {
                    elem->colors[j].a = 0;
                } else {
                    elem->colors[j].a = alpha;
                }
            }
        }
        break;
    }
    anim->form = &anim->local;
    return busy;
}
