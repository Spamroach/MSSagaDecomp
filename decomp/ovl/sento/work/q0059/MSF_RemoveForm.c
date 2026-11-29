#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; union { MsfColor color; struct { u8 r; u8 g; u8 b; u8 alpha; }; }; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
/* code */
/* Removes the 2D elements of a form (freeing a part's texture when it owns an image). */
s32 MSF_RemoveForm(MsfForm *form)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        MSF_Remove2D(elem, part->tex != NULL && part->tex->image != NULL);
        elem++;
        part++;
    }
    return 1;
}
