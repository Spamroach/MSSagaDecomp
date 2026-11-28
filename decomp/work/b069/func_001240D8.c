#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
/* code */
/* Unlinks all 2D draw primitives in use by the font system; returns how many there were. */
s32 func_001240D8(void)
{
    s32 count = D_004431C8.primBusy;
    s32 i;
    s32 id;

    if (count != 0) {
        id = D_004431C8.primId;
        for (i = count - 1; i >= 0; i--) {
            B3D_UnLink2DDrawPrim(id);
            id++;
        }
        D_004431C8.primBusy = 0;
    }
    return count;
}
