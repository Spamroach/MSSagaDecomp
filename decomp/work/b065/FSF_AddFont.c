#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern void func_001240B8(FsfFontSlot *slot);
extern u8 func_00124298(u8 id);
/* code */
/* Starts loading a font file into a free slot (or into the given buffer); returns the font id or an error code. */
s32 FSF_AddFont(s32 font, s32 arg1, s32 arg2, u32 mask)
{
    u16 fileId = font;
    u8 id = arg1;
    FsfFontSlot *slot;
    u8 index;

    index = func_00124298(id);
    if (index == 0xFF) {
        return id;
    }
    if (index == 0xFD) {
        return 0xFD;
    }
    slot = &D_004431C8.fonts[index];
    if (mask == 0xFFFFFFFF) {
        slot->state |= 0x40;
    } else {
        slot->info = (FsfFontInfo *)mask;
    }
    slot->fileId = fileId;
    slot->readId = _DISC_RegistReadFile(slot->fileId, 4, mask);
    if (slot->readId < 0) {
        func_001240B8(slot);
        return 0xFE;
    }
    slot->state = (slot->state & 0xF0) | 2;
    if (arg2 == 1) {
        slot->state |= 0x80;
    }
    return slot->font;
}
