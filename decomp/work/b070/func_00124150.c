#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
extern void func_00124150(FsfFontInfo *file, FsfFontSlot *slot);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern s32 B3D_SetImageTexture(s32 *chunk, s32 addressMode, s32 filterMode, s32 depth, s32 handle);
extern u8 *D_004432A0;
/* code */
/* Copies a font file's header into the slot's buffer and creates a texture for every glyph page. */
void func_00124150(FsfFontInfo *file, FsfFontSlot *slot)
{
    s32 i = 0;
    s32 count;
    s32 handle;

    slot->info = (FsfFontInfo *)(D_004432A0 + (slot->font << 13));
    memcpy(slot->info, file, file->textures[0]);
    count = file->numAS + file->numSJ;
    handle = slot->font * 15 + 1;
    for (; i < count; i++, handle++) {
        slot->info->textures[i] = B3D_SetImageTexture((s32 *)((u8 *)file + file->textures[i]), 0, 1, -1, handle);
    }
}
