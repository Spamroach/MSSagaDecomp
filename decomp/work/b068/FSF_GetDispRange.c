#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
extern s32 D_004432B4;
extern FsfDrawState D_004431E4;
/* code */
/* Returns the current text display range (left/top and width/height); 0 when no font is set. */
s32 FSF_GetDispRange(f32 *left, f32 *top, f32 *width, f32 *height)
{
    FsfDrawWork *work;
    FsfDispRange *disp;

    work = (FsfDrawWork *)&D_004431E4;
    disp = &work->disp;
    if (work->cur.unk30 == 0xFF) {
        return 0;
    }
    if (left != NULL) {
        *left = work->primBusy ? work->disp.left : 0.0f;
    }
    if (top != NULL) {
        *top = D_004432B4 ? disp->top : 0.0f;
    }
    if (width != NULL) {
        *width = D_004432B4 ? disp->right - disp->left : 0.0f;
    }
    if (height != NULL) {
        *height = D_004432B4 ? disp->bottom - disp->top : 0.0f;
    }
    return 1;
}
