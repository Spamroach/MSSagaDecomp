#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
/* code */
/* Resets the current draw state's size, spacing (and optionally color/canning) from the current font. */
void func_00125D60(s32 reset)
{
    FsfSystem *sys = &D_004431C8;
    FsfDrawState *cur = (FsfDrawState *)&sys->cur;
    FsfFontInfo *font = sys->curSlot->info;

    cur->size = font->heightSJ;
    cur->scale = 1.0f;
    if (reset) {
        cur->color.word = 0xFFFFFFFF;
    }
    cur->lineSpace = font->heightSJ;
    if (reset) {
        cur->canning = 0;
    }
    cur->spaceSizeAS = font->widthAS;
    cur->spaceSizeSJ = font->widthSJ;
}
