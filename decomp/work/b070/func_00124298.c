#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
/* code */
/* Assigns a font id (or the lowest unused one when 0xFF) to a free font slot; returns the slot index. */
u8 func_00124298(u8 font)
{
    FsfFontSlot *slot = D_004431C8.fonts;
    s32 used = 0;
    s32 freeSlot = -1;
    s32 i;

    for (i = 0; i < 2; i++, slot++) {
        if (slot->font != 0xFF) {
            used |= 1 << slot->font;
            if (slot->font == font) {
                return 0xFF;
            }
        } else if (freeSlot < 0) {
            freeSlot = i;
        }
    }
    if (freeSlot < 0) {
        return 0xFD;
    }
    if (font == 0xFF) {
        for (i = 0; i < 2; i++) {
            u32 bit = 1 << i;
            if (!(used & bit)) {
                break;
            }
        }
        font = i;
    }
    D_004431C8.fonts[freeSlot].font = font;
    return freeSlot;
}
