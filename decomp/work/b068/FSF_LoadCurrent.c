#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
extern FsfDrawState D_004431E4;
extern void FSF_ResetFocus(void);
/* code */
/* Restores the draw state from src (or from the internal save slot when src is NULL) and refocuses on its font. */
void FSF_LoadCurrent(FsfDrawState *src)
{
    FsfDrawState *cur;
    FsfImage *image;

    if (src == NULL) {
        src = &((FsfDrawWork *)&D_004431E4)->saved;
    }
    *(FsfDrawState *)&D_004431E0.cur = *src;
    cur = (FsfDrawState *)&D_004431E0.cur;
    image = (FsfImage *)FSF_GetCurrentImage(cur->unk30);
    if (image != NULL) {
        D_004431E0.image = image;
        FSF_ResetFocus();
    }
}
