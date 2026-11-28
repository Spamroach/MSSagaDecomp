#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MsfColor { u8 r; u8 g; u8 b; u8 a; } MsfColor;
typedef struct MsfFormPart { u8 pad0[0x15]; u8 alpha; u8 pad16[6]; } MsfFormPart;
typedef struct MsfSprite { u8 pad0[8]; u16 unk8; s16 unkA; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; MsfColor colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MsfSprite;
typedef struct MsfRect { s32 x; s32 y; s32 w; s32 h; } MsfRect;
typedef struct MsfFormElem { MsfSprite *sprite; f32 x; f32 y; f32 unkC; f32 unk10; u8 pad14[8]; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; MsfColor *colors; u32 flags; } MsfFormElem;
typedef struct MsfForm { MsfFormPart *parts; MsfFormElem *elems; s16 count; s16 padA; s16 width; s16 height; } MsfForm;
typedef struct MsfMsgAnim { s8 type; u8 unk1; u8 pad2[2]; s32 unk4; MsfForm *form; MsfForm local; s16 unk1C; s16 unk1E; f32 fade; } MsfMsgAnim;
typedef struct MsfPgcurMesh { u8 pad0[0x60]; MsfColor *colors; } MsfPgcurMesh;
typedef struct MsfPgcurObj { MsfFormPart *parts; MsfPgcurMesh *mesh; } MsfPgcurObj;
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 unk5; u8 pad6[2]; MsfColor color; s32 unkC; MsfPgcurObj *obj; MsfForm local; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 unk4; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 x; s16 y; s16 w; s16 h; u8 pad44[2]; s16 lines; u8 pad48[0x24]; f32 unk6C; u8 pad70[0x16]; s16 lineGap; u8 pad88[0xE]; u16 fontW; u16 fontH; u16 fontWAS; u8 pad9C[0x10]; s16 unkAC; u8 padAE[0x6A]; char colorTag[0x13]; u8 pad12B[0x38]; char colorTag2[0x10]; char colorTag3[0x11]; u32 attr; s16 unk188; s16 unk18A; u8 pad18C[0xC]; u8 drawState[0xC]; s16 posX; s16 posY; u16 unk1A8; u16 unk1AA; u8 pad1AC[0x24]; u8 unk1D0; u8 pad1D1[0x37]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
typedef struct MsfAnimDef { s32 unk0; s16 type; s16 unk6; MsfColor color; void *formDef; void *formWork; } MsfAnimDef;
typedef struct MsfMsgDef { u16 x; u16 y; u16 w; u16 h; s16 columns; s8 lines; s8 lineGap; u32 attr; MsfAnimDef *anim; MsfAnimDef *pgcur; MsfAnimDef *edcur; MsfAnimDef *slcur; } MsfMsgDef;
typedef struct MsfSystem { MsfMsgContext *ctx; s32 unk4; Task *task; } MsfSystem;
extern MsfSystem D_0059E098;
extern MsfMsgContext D_005EC5D0[2];
extern void MSF_Update2D(MsfFormElem *elem, u32 flags);
/* code */
/* Sets up a textured 2D quad prim at (x, y) of size w x h and fills a form element for it; returns 1 on success. */
s32 func_00565888(MsfFormElem *elem, s32 primId, s32 type, s32 texture, u16 w, u16 h, MsfColor *colors, MsfRect *rect, s16 x, s16 y, u8 unkE, u32 flags)
{
    MsfSprite *prim;
    f32 fx;
    f32 fy;
    f32 fw;
    f32 fh;
    s32 i;

    prim = (MsfSprite *)B3D_Get2DDrawPrim(primId);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = type;
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->texture = texture;
    prim->unkF = 3;
    fx = x;
    fy = y;
    fw = w;
    fh = h;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->unkE = unkE;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->x[0] = prim->x[3] = fx;
    prim->y[0] = prim->y[1] = fy;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[3] = prim->y[2] = y + h;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 65535.0f;
    B3D_Link2DDrawPrim(primId);
    memset(elem, 0, sizeof(MsfFormElem));
    elem->x = fx;
    elem->y = fy;
    elem->unkC = fw;
    elem->unk10 = fh;
    elem->sprite = prim;
    if (rect == NULL) {
        elem->unk24 = w;
        elem->unk28 = h;
        elem->unk20 = 0;
        elem->unk1C = 0;
    } else {
        elem->unk1C = rect->x;
        elem->unk20 = rect->y;
        elem->unk24 = rect->w;
        elem->unk28 = rect->h;
        elem->unkC = rect->w;
        elem->unk10 = rect->h;
        MSF_Update2D(elem, 0xA0000000);
    }
    elem->colors = prim->colors;
    elem->flags |= flags;
    if (flags & 0x8000) {
        prim->unkF = 0;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    }
    if (elem->flags & 0x6000) {
        MSF_Update2D(elem, 0x40000000);
    }
    if (flags & 1) {
        elem->sprite->unk8 ^= 1;
    }
    if (elem->flags & 0xC0000000) {
        MSF_Update2D(elem, 0x04000000);
    }
    if (elem->flags & 0x20000000) {
        elem->sprite->unkD = 3;
    }
    return 1;
}
