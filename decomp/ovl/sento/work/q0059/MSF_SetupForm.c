#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; union { MsfColor color; struct { u8 r; u8 g; u8 b; u8 alpha; }; }; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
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
            MSF_Setup2DColWnd(elems, parts->type, prio, parts->w, parts->h, parts->color,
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
