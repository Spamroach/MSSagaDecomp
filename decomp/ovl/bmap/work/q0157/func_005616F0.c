#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Animation of the event message window frame: fade in (mode 0/1) or fade out (mode 2); returns 1 while still busy. */
s32 func_005616F0(MsfMsgContext *ctx, s32 mode)
{
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    s32 busy;
    s32 alpha;
    s32 i;
    s32 j;

    anim = &ctx->anim;
    form = (MsfForm *)D_00649578;
    busy = 1;
    anim->form = form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (ctx->flags & 0x2000000) {
            func_00561A08(ctx, 1, 1);
            anim->fade = 0.0f;
            break;
        }
        if (MSM_AttrForm((Task *)form, 1)) {
            MSF_UpdateForm(anim->form, 0x10000000);
        }
        anim->fade = 1.0f;
        func_00561A08(ctx, 1, 1);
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
                alpha = form->parts[i].color.a * (1.0f - anim->fade);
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
