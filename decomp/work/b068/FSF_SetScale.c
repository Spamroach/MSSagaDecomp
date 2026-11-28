#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
extern FsfDrawState D_004431E4;
extern f32 FSF_GetFocusXPos(s32 mode);
extern f32 FSF_GetFocusYPos(s32 mode);
/* code */
/* Sets the text scale around an origin, refocusing the display range; returns the previous scale. */
f32 FSF_SetScale(s16 x, s16 y, f32 scale)
{
    FsfDrawWork *work;
    FsfFocus *focus;
    FsfDispRange *disp;
    s16 originX;
    s16 originY;
    f32 old;

    work = (FsfDrawWork *)&D_004431E4;
    focus = &work->cur.focus;
    disp = &work->disp;
    originX = x + work->cur.focus.x;
    originY = y + focus->y;
    focus->posX = (FSF_GetFocusXPos(0) - originX) * scale + originX;
    focus->posY = (FSF_GetFocusYPos(0) - originY) * scale + originY;
    if (disp->unk10 < 0) {
        work->disp.left = disp->right = focus->posX;
        disp->top = disp->bottom = focus->posY;
    }
    old = work->cur.zoom;
    work->cur.zoom = scale;
    work->cur.scaleX = x;
    work->cur.scaleY = y;
    return old;
}
