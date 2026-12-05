#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_005616F0(MsfMsgContext *ctx, s32 mode);
extern MsfColor D_00598498[4];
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
    if (D_00597164 == 0) {
        result = func_005616F0(ctx, mode);
        D_00597168 = result;
        return result;
    }
    anim = &ctx->anim;
    form = anim->form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (anim->fade != 0.0f) {
            for (j = 0; j < 4; j++) {
                elem->colors[j] = D_00598498[j];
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
            alpha = form->parts[i].color.a * (1.0f - anim->fade * 0.5f);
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
    D_00597168 = result;
    return result;
}
