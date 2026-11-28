#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
typedef struct FsfGlyph { s32 index; s16 u; s16 v; u16 width; u16 height; FsfFontSlot *slot; } FsfGlyph;
/* code */
/* Allocates a 2D sprite primitive for one glyph and links it for drawing; returns it or NULL. */
B3d2DDrawPrim *func_00125E20(FsfDrawWork *work, s32 texture, FsfGlyph *glyph, B3dRGBA color, f32 x, f32 y, f32 scale)
{
    B3d2DDrawPrim *prim;
    s32 id;
    u8 camera;

    id = func_00124230();
    if (id < 0) {
        return NULL;
    }
    prim = B3D_Get2DDrawPrim(id);
    camera = func_00125F48();
    prim->unkC = camera;
    prim->unk8 = 0x909;
    prim->unkD = 1;
    prim->unkF = work->cur.timing;
    prim->unk28 = texture;
    prim->color = color;
    prim->unk2A = glyph->u;
    prim->unk2C = glyph->v;
    prim->unk2E = glyph->width;
    prim->unk30 = glyph->height;
    prim->unk38 = scale;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 65535.0f;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk3C = 0;
    if (prim->unkF == 0) {
        prim->unk48 = 0.0f;
    }
    prim->unkE = work->cur.priority;
    B3D_Link2DDrawPrim(id);
    return prim;
}
