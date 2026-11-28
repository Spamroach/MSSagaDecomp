#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
/* code */
/* Gets the SJ glyph size of the font image with the given id; returns 0 if the image is missing. */
s32 FSF_GetImageFontSizeSJ(u8 id, u16 *width, u16 *height)
{
    FsfFontSlot *slot;

    slot = FSF_GetCurrentImage(id);
    if (slot == NULL) {
        return 0;
    }
    if (width != NULL) {
        *width = slot->info->numSJ != 0 ? slot->info->widthSJ : 0;
    }
    if (height != NULL) {
        *height = slot->info->numSJ != 0 ? slot->info->heightSJ : 0;
    }
    return 1;
}
