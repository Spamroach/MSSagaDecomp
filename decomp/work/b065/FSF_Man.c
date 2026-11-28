#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
extern void func_00124150(FsfFontInfo *file, FsfFontSlot *slot);
extern s32 func_001240D8(void);
extern s32 DISC_ReadEndChk(s32 readId);
extern u8 FSF_SetFont(u8 font);
extern void FSF_ResetFocus(void);
/* code */
/* Per-frame font manager: finishes fonts whose file read completed and selects them if requested. */
void FSF_Man(void)
{
    FsfFontSlot *slot;
    s32 i;
    s32 reset;
    void *data;

    reset = func_001240D8();
    slot = D_004431C8.fonts;
    for (i = 1; i >= 0; i--, slot++) {
        if ((slot->state & 0xF) == 2 && (s16)DISC_ReadEndChk((s8)slot->readId) == 1) {
            if (slot->state & 0x40) {
                data = func_00125FE8(slot->fileId);
            } else {
                data = slot->info;
            }
            func_00124150(data, slot);
            if (slot->state & 0x40) {
                func_00126038(slot->fileId);
            }
            slot->state = (slot->state & 0xF0) | 1;
            if (slot->state & 0x80) {
                slot->state &= 0x7F;
                FSF_SetFont(slot->font);
            }
        }
    }
    if (reset) {
        FSF_ResetFocus();
    }
}
