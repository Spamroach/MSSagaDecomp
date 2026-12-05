#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Builds the 2D elements of a form from its part list (terminated by type -1) at position (x, y). */
s32 MSF_SetupForm(MsfForm *form, MsfFormPart *parts, MsfFormElem *elems, s32 prio, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfPartTex *tex;
    MsfUV *uv;
    s32 count;
    s32 i;

    memset(form, 0, sizeof(MsfForm));
    form->parts = parts;
    form->elems = elems;
    form->alpha = alpha;
    form->width = x;
    form->height = y;
    count = 0;
    while (parts->type != -1) {
        tex = parts->tex;
        if (tex == NULL) {
            MSF_Setup2DColWnd(elems, parts->type, prio, parts->w, parts->h, *(B3dRGBA *)&parts->color,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
        } else {
            uv = (tex->uv.w != 0 || tex->uv.h != 0) ? &tex->uv : NULL;
            MSF_Setup2DSprite(elems, parts->type, prio, tex->texture, tex->image, uv,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
            if (elems->unkC == 0.0f && elems->unk10 == 0.0f) {
                elems->unkC = parts->w;
                elems->unk10 = parts->h;
                MSF_Update2D(elems, 0x80000000);
            }
            for (i = 0; i < 4; i++) {
                elems->colors[i] = parts->color;
            }
        }
        count++;
        parts++;
        elems++;
    }
    form->count = count;
    return 1;
}
