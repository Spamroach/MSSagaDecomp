#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
/* code */
/* Returns the font slot holding the given font id, or NULL. */
FsfFontSlot *FSF_GetCurrentImage(u8 font)
{
    FsfFontSlot *slot = D_004431C8.fonts;
    s32 i;

    if (font == 0xFF) {
        return NULL;
    }
    for (i = 1; i >= 0; i--, slot++) {
        if (slot->font == font) {
            break;
        }
    }
    return i < 0 ? NULL : slot;
}
