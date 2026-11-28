#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfUV { s32 u; s32 v; s32 w; s32 h; } MsfUV;
typedef struct MsfPartTex { s32 texture; void *image; MsfUV uv; } MsfPartTex;
typedef struct MsfFormPart { s32 type; MsfPartTex *tex; s16 x; s16 y; u8 alphaAdd; u8 padD; s16 w; s16 h; MsfColor color; u8 pad16[2]; u32 attr; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 padD; u8 unkE; u8 padF[0x49]; u16 u[4]; u16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 texture; } MsfSprite;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; f32 originX; f32 originY; MsfUV uv; MsfColor *colors; u32 attr; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 alpha; s16 width; s16 height; } MsfForm;
extern MsfColor D_0059E088[];
extern s32 func_00565888(MsfFormElem *elem, s32 type, s32 prio, s32 texture, u16 width, u16 height, MsfColor *colors, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DColWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor color, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr);
extern s32 MSF_Update2D(MsfFormElem *elem, u32 flags);
extern s32 MSF_Remove2D(MsfFormElem *elem, s32 freeTexture);
/* code */
/* Removes all 2D elements of a form, freeing the textures of parts that loaded their own image. */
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
