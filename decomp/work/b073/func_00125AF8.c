#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
extern f32 func_00124360(char *text, s32 mode);
extern void func_00125F98(s32 prim, f32 dx, f32 dy);
/* code */
/* Lays out one line of text and aligns its glyphs inside the region (right/center/justify); returns the line width. */
f32 func_00125AF8(char *text, s32 mode)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfFocus *focus = &work->cur.focus;
    FsfRegion *region = &work->cur.region;
    FsfDispRange *disp = &work->disp;
    f32 regionWidth = (u16)region->y * work->cur.zoom;
    u8 align = region->mode;
    s16 left;
    s32 firstPrim;
    s32 count;
    f32 width;
    f32 spacing;
    f32 shift;
    f32 step;
    s32 i;
    s32 n;

    if (*text == 0) {
        return 0.0f;
    }
    left = focus->x + work->cur.scaleX;
    firstPrim = D_004431C8.primBusy;
    focus->posX = (focus->x + work->cur.region.x - left) * work->cur.zoom + left;
    width = func_00124360(text, 0);
    if (mode == 0) {
        focus->posX += regionWidth;
    }
    if (width == 0.0f) {
        return 0.0f;
    }
    count = disp->charCount;
    if (count == 0) {
        return 0.0f;
    }
    spacing = work->cur.canning * work->cur.zoom * work->cur.scale;
    width -= spacing;
    if (align == 1 || align == 2 || (count == 1 && align == 3)) {
        shift = regionWidth - width;
        if (align == 2) {
            shift *= 0.5f;
        }
        for (i = D_004431C8.primBusy - 1 - firstPrim; i >= 0; i--) {
            func_00125F98(D_004431C8.primId + firstPrim + i, shift, 0.0f);
        }
    } else if (align == 3) {
        step = (regionWidth - width) / (count - 1);
        for (i = D_004431C8.primBusy - 1 - firstPrim; i > 0; i--) {
            n = i;
            if (work->cur.flags & 0x400) {
                n = i / 2;
            }
            func_00125F98(D_004431C8.primId + firstPrim + i, n * step, 0.0f);
        }
    }
    return width + spacing;
}
