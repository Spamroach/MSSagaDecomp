#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
/* code */
/* Returns nonzero when the font is loaded and ready to use. */
s32 FSF_QueryFont(s32 font)
{
    FsfFontSlot *slot = FSF_GetCurrentImage(font);

    if (slot == NULL) {
        return 0;
    }
    return (slot->state & 0xF) == 1;
}
