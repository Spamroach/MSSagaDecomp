#include "common.h"
#include "game_decls.h"
/* decls */
typedef union FsfColor { B3dRGBA rgba; u32 word; } FsfColor;
typedef struct FsfRegion { s16 x; s16 y; u8 mode; u8 pad5[3]; } FsfRegion;
typedef struct FsfDrawState { u8 pad0[8]; FsfColor color; u8 padC[0x1C]; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; } FsfDrawState;
extern FsfDrawState D_004431E4;
/* code */
/* Sets the text color and returns the previous one. */
B3dRGBA FSF_SetFontColor(u8 r, u8 g, u8 b, u8 a)
{
    FsfColor old;

    old.word = D_004431E4.color.word;
    D_004431E4.color.word = (a << 24) | (b << 16) | (g << 8) | r;
    return old.rgba;
}
