#include "common.h"
#include "game_decls.h"
/* decls */
typedef union FsfColor { B3dRGBA rgba; u32 word; } FsfColor;
typedef struct FsfRegion { s16 x; s16 y; u8 mode; u8 pad5[3]; } FsfRegion;
typedef struct FsfDrawState { u8 pad0[8]; FsfColor color; u8 padC[0x1C]; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; } FsfDrawState;
extern FsfDrawState D_004431E4;
/* code */
/* Sets the text region origin and mode; returns the previous mode. */
u8 FSF_SetRegion(s16 x, s16 y, u8 mode)
{
    FsfRegion *region;
    u8 old;

    D_004431E4.region.x = x;
    region = &D_004431E4.region;
    old = region->mode;
    region->y = y;
    region->mode = mode;
    return old;
}
