#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; union { MsfColor color; struct { u8 r; u8 g; u8 b; u8 alpha; }; }; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
/* code */
/* Applies the form's position and alpha to every element and updates its quad. */
s32 MSF_UpdateForm(MsfForm *form, u32 flags)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        if (flags & 0x80000000) {
            elem->x = form->width + part->x;
            elem->y = form->height + part->y;
        }
        if (flags & 0x08000000) {
            elem->sprite->unkE = form->alpha + part->alphaAdd;
        }
        MSF_Update2D(elem, flags);
        elem++;
        part++;
    }
    return 1;
}
