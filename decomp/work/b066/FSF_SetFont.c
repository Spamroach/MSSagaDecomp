#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
extern void func_00125D60(s32 mode);
/* code */
/* Selects the current font; returns the previously selected font (0xFF if the font is unusable). */
u8 FSF_SetFont(u8 font)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfImage *image;
    u8 old;

    image = (FsfImage *)FSF_GetCurrentImage(font);
    if (image == NULL || (image->type & 0xF) != 1) {
        return 0xFF;
    }
    old = cur->font;
    D_004431E0.image = image;
    cur->font = font;
    func_00125D60(0);
    if (old == 0xFF) {
        return font;
    }
    return old;
}
