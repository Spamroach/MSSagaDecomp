#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
extern void func_001240B8(FsfFontSlot *slot);
extern s32 func_001240D8(void);
extern s32 B3D_DelTexture(s32 id);
/* code */
/* Unloads a font: frees its textures, cancels a pending read and deselects it; returns the id or 0xFF. */
s32 FSF_RemoveFont(u8 font)
{
    FsfCurrent *cur;
    FsfFontSlot *slot;
    s32 count;
    s32 i;

    func_001240D8();
    slot = FSF_GetCurrentImage(font);
    if (slot == NULL) {
        return 0xFF;
    }
    if (slot->info != NULL) {
        count = slot->info->numAS + slot->info->numSJ;
        for (i = 0; i < count; i++) {
            B3D_DelTexture(slot->info->textures[i]);
        }
    }
    if ((slot->state & 0xF) == 2) {
        DISC_ReadCancel((s8)slot->readId);
    }
    func_001240B8(slot);
    cur = &D_004431C8.cur;
    if (cur->font == font) {
        D_004431C8.curSlot = NULL;
        cur->font = 0xFF;
    }
    return font;
}
