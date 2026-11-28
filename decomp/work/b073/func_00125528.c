#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfSystem { FsfFontSlot fonts[2]; FsfFontSlot *curSlot; FsfCurrent cur; u8 padC8[0x14]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfSystem;
extern FsfSystem D_004431C8;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
typedef struct FsfGlyph { s32 index; s16 u; s16 v; u16 width; u16 height; FsfFontSlot *slot; } FsfGlyph;
extern FsfFontSlot *FSF_GetCurrentImage(u8 font);
extern u16 FSA_as2sjtbl[];
extern s32 FSF_BSearchSJ_asm(u16 code, void *table, u16 count);
/* code */
/* Decodes one ASCII/kana/Shift-JIS character and looks up its glyph cell (falling back to the other font, then glyph 25); returns the text after it. */
char *func_00125528(char *text, FsfGlyph *glyph)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431C8.cur;
    FsfFontInfo *font = D_004431C8.curSlot->info;
    FsfFontSlot *slot;
    FsfFontInfo *other;
    u8 *kern;
    u16 *table;
    u8 lead;
    u8 trail;
    s32 code;
    s32 index;
    u16 cols;
    u16 rows;
    s32 col;
    s32 row;
    s32 page;
    s32 line;
    s32 i;

    glyph->slot = D_004431C8.curSlot;
    lead = text[0];
    trail = text[1];
    if ((u8)(lead - 0x20) < 0x60 || (u8)(lead + 0x60) < 0x40) {
        index = (lead < 0x80) ? lead - 0x20 : lead - 0x40;
        text++;
        if ((work->cur.flags & 0x8000) && font->numSJ != 0) {
            trail = FSA_as2sjtbl[index];
            lead = FSA_as2sjtbl[index] >> 8;
            goto shift_jis;
        }
        if (font->numAS == 0) {
            glyph->index = -1;
            return text;
        }
        cols = (u16)(font->texWidthAS / font->widthAS);
        rows = (u16)(font->texHeightAS / font->heightAS);
        row = index / cols;
        col = index % cols;
        page = row / rows;
        line = row % rows;
        glyph->index = page;
        glyph->u = col * font->widthAS;
        glyph->v = line * font->heightAS;
        glyph->width = font->widthAS;
        glyph->height = font->heightAS;
        if (work->cur.flags & 0x4000) {
            if (font->kernTableASOfs != 0) {
                kern = (u8 *)font + font->kernTableASOfs + index;
                glyph->u += *kern & 0xF;
                glyph->width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
        return text;
    }
    if ((u8)(lead + 0x7F) >= 0x1F && (u8)(lead + 0x20) >= 0x10) {
        return text;
    }
    text += 2;
    if (font->numSJ == 0) {
        glyph->index = -1;
        return text;
    }
shift_jis:
    code = (lead << 8) | trail;
    index = FSF_BSearchSJ_asm(code, (u8 *)font + font->glyphTableOfs, font->numGlyphsSJ);
    if (index < 0) {
        for (i = 0; i < 2; i++) {
            if (i == glyph->slot->font) {
                continue;
            }
            slot = FSF_GetCurrentImage(i);
            if (slot == NULL) {
                continue;
            }
            other = slot->info;
            if (other->numSJ == 0) {
                continue;
            }
            if (*(s32 *)&other->widthSJ != *(s32 *)&font->widthSJ) {
                continue;
            }
            index = FSF_BSearchSJ_asm((lead << 8) | trail, (u8 *)other + other->glyphTableOfs, other->numGlyphsSJ);
            if (index >= 0) {
                glyph->slot = slot;
                font = slot->info;
                break;
            }
        }
        if (index < 0) {
            index = 25;
        }
    }
    cols = (u16)(font->texWidthSJ / font->widthSJ);
    rows = (u16)(font->texHeightSJ / font->heightSJ);
    row = index / cols;
    col = index % cols;
    page = row / rows;
    line = row % rows;
    glyph->index = page + font->numAS;
    glyph->u = col * font->widthSJ;
    glyph->v = line * font->heightSJ;
    glyph->width = font->widthSJ;
    glyph->height = font->heightSJ;
    if (work->cur.flags & 0x2000) {
        if (font->kernTableSJOfs != 0) {
            table = (u16 *)((u8 *)font + font->kernTableSJOfs);
            index = FSF_BSearchSJ_asm((lead << 8) | trail, table + 1, table[0]);
            if (index >= 0) {
                kern = (u8 *)table + (table[0] * 2 + 2) + index;
                glyph->u += *kern & 0xF;
                glyph->width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
    }
    return text;
}
