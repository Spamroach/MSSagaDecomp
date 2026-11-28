#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
extern FsfDrawState D_004431E4;
/* code */
/* Sets the draw priority and returns the previous one. */
u16 FSF_SetPriority(u16 priority)
{
    u16 old;

    old = D_004431E4.priority;
    D_004431E4.priority = priority;
    return old;
}
