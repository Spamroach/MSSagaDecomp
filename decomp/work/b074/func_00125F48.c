#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
extern FsfDrawState D_004431E4;
typedef struct B3dCameraState { u8 pad0[0x10]; s8 unk10; u8 pad11[0xF]; u16 flags; } B3dCameraState;
/* code */
/* Returns field 0x10 of the text camera (the clip camera while clipping), or -1 when it is not enabled. */
s32 func_00125F48(void)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    B3dCameraState *camera;

    camera = B3D_GetCamera(work->cur.focus.clipEnable == 0 ? work->camera : work->clipCamera);
    if (camera->flags & 1) {
        return camera->unk10;
    }
    return -1;
}
