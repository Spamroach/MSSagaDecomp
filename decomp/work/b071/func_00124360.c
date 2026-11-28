#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfFontInfo { u8 pad0[2]; u16 numGlyphsSJ; u16 numAS; u16 numSJ; u16 texWidthAS; u16 texHeightAS; u16 texWidthSJ; u16 texHeightSJ; u16 widthAS; u16 heightAS; u16 widthSJ; u16 heightSJ; u8 pad18[2]; u16 glyphTableOfs; u16 kernTableASOfs; u16 kernTableSJOfs; s32 textures[1]; } FsfFontInfo;
typedef struct FsfFontSlot { s16 fileId; s16 readId; u8 font; u8 state; u8 pad6[2]; FsfFontInfo *info; } FsfFontSlot;
typedef struct FsfFocus { s16 x; s16 y; u16 width; u8 pad6[2]; s16 unk8; u8 padA[2]; f32 posX; f32 posY; u8 pad14[4]; u16 clipEnable; u8 pad1A[2]; } FsfFocus;
typedef struct FsfDrawState { f32 size; f32 scale; FsfColor color; FsfFocus focus; FsfRegion region; u8 unk30; s8 canning; s16 lineSpace; u8 spaceSizeAS; u8 spaceSizeSJ; u8 tabSize; u8 baseLine; u16 priority; u16 timing; u16 flags; u8 pad3E[2]; f32 zoom; s16 scaleX; s16 scaleY; FsfColor tint; } FsfDrawState;
typedef struct FsfDispRange { f32 left; f32 right; f32 top; f32 bottom; s32 unk10; f32 lineTop; f32 lineBottom; s32 charCount; } FsfDispRange;
typedef struct FsfDrawWork { FsfDrawState cur; FsfDrawState saved; FsfDispRange disp; u8 padB8[8]; s32 camera; s32 clipCamera; s32 primId; s32 primNum; s32 primBusy; } FsfDrawWork;
typedef struct FsfGlyph { s32 index; s16 u; s16 v; u16 width; u16 height; FsfFontSlot *slot; } FsfGlyph;
typedef struct TextTagStack {
    f32 size[4];
    u8 color[4][3];
    u8 align[4];
    u8 font[4];
    u8 colorNo[4];
    u8 sa[4];
    u8 ss[4];
    u8 tb[4];
    u8 bl[4];
    u16 pr[4];
    s8 sizeDepth;
    s8 colorDepth;
    s8 alignDepth;
    s8 fontDepth;
    s8 colorNoDepth;
    s8 saDepth;
    s8 ssDepth;
    s8 tbDepth;
    s8 blDepth;
    s8 prDepth;
    u8 pad4A[2];
    s32 changed;
} TextTagStack;
/* The tag stack with its ten depth counters (and padding) seen as three words, for clearing them. */
typedef struct TextTagDepthWords { u8 pad0[0x40]; s32 word[3]; s32 changed; } TextTagDepthWords;
extern TextTagStack D_004432B8;
extern u8 *func_00124CC8(u8 *text, TextTagStack *stack);
extern s32 D_004432B4;
extern s32 D_0044328C;
extern char *func_00125528(char *text, FsfGlyph *glyph);
extern B3d2DDrawPrim *func_00125E20(FsfDrawWork *work, f32 x, f32 y, s32 texture, FsfGlyph *glyph, B3dRGBA color, f32 scale);
extern void func_001258E0(f32 height);
extern void func_00124C38(f32 lineStartX, f32 scale);
/* code */
/* Draws a text string at the focus position (handling tags, line breaks, tabs and wrapping); returns the drawn width.
 * Needed for the match: the color/tint pointers are taken inside the channel loops, the scale is converted
 * anew at each use ((f32)scale * (1.0f / 4096.0f)), and the tag stack pointer is a local of the tag block. */
f32 func_00124360(char *text, s8 *spacing)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfFocus *focus = &work->cur.focus;
    FsfDispRange *disp = &work->disp;
    B3dRGBA color;
    FsfGlyph glyph;
    B3dRGBA shadow;
    B3dRGBA *shadowPtr;
    s32 scale;
    s32 count;
    s32 newLine;
    s32 afterBreak;
    s32 i;
    s32 originX;
    s32 column;
    s32 texture;
    s8 gap;
    u8 width;
    u8 c;
    u8 alpha;
    char *tagStart;
    B3d2DDrawPrim *prim;
    f32 zoom;
    f32 lineStartX;
    f32 wrapX;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 step;
    f32 tabWidth;
    f32 advance;
    f32 shadowX;
    f32 shadowY;

    count = 0;
    for (i = 2; i >= 0; i--) {
        ((TextTagDepthWords *)&D_004432B8)->word[i] = 0;
    }
    originX = (s16)(focus->x + work->cur.scaleX);
    zoom = work->cur.zoom;
    minX = maxX = focus->posX;
    minY = maxY = focus->posY;
    lineStartX = (f32)(focus->x + focus->unk8 - originX) * zoom + (f32)originX;
    if (work->cur.flags & 0x1000) {
        wrapX = (f32)(focus->x + focus->width - originX) * zoom + (f32)originX;
    }
    scale = zoom * work->cur.scale * 4096.0f;
    for (i = 0; i < 4; i++) {
        u8 *src = (u8 *)&work->cur.color;
        u8 *tint = (u8 *)&work->cur.tint;
        s32 value;

        value = (f32)src[i] * ((f32)tint[i] / 255.0f);
        value = value >= 0 ? (value < 0x100 ? value : 0xFF) : 0;
        ((u8 *)&color)[i] = value;
    }
    if (disp->unk10 < 0) {
        disp->lineTop = focus->posY;
        disp->unk10 = D_004432B4;
        disp->lineBottom = focus->posY + work->cur.size * work->cur.zoom;
    }

    while ((c = *text) != 0) {
        newLine = 0;
        if (c == '<') {
            TextTagStack *tag = &D_004432B8;

            tagStart = text;
            text = (char *)func_00124CC8((u8 *)text, tag);
            c = *text;
            if (tag->changed == 1) {
                scale = work->cur.zoom * work->cur.scale * 4096.0f;
            }
            if (tag->changed == 2) {
                for (i = 0; i < 4; i++) {
                    u8 *src = (u8 *)&work->cur.color;
                    u8 *tint = (u8 *)&work->cur.tint;
                    s32 value;

                    value = (f32)src[i] * ((f32)tint[i] / 255.0f);
                    value = value >= 0 ? (value < 0x100 ? value : 0xFF) : 0;
                    ((u8 *)&color)[i] = value;
                }
            }
            if (c == '<' && (u8)(u32)tagStart != (u8)(u32)text) {
                continue;
            }
            if (c == 0) {
                break;
            }
        }
        if (c == '\n' || c == '\r') {
            text++;
            func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            newLine = 1;
            if ((c == '\n' && *text == '\r') || (c == '\r' && *text == '\n')) {
                text++;
            }
            if (*text == 0) {
                D_0044328C = -1;
            }
        } else if (c == '\t') {
            text++;
            tabWidth = (f32)work->cur.spaceSizeAS * ((f32)scale * (1.0f / 4096.0f));
            column = (focus->posX - lineStartX) / tabWidth + 0.5f;
            column += work->cur.tabSize - column % work->cur.tabSize;
            focus->posX = lineStartX + tabWidth * (f32)column;
        } else if (c == ' ') {
            width = work->cur.spaceSizeAS;
            gap = work->cur.canning;
            if (spacing != NULL) {
                gap = *spacing++;
            }
            if (work->cur.flags & 0x8000) {
                width = work->cur.spaceSizeSJ;
            }
            afterBreak = 0;
            advance = (f32)(width + gap) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                count++;
                focus->posX += advance;
            }
            text++;
        } else if (c == 0x81 && (u8)text[1] == 0x40) {
            gap = work->cur.canning;
            if (spacing != NULL) {
                gap = *spacing++;
            }
            afterBreak = 0;
            advance = (f32)(work->cur.spaceSizeSJ + gap) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                count++;
                focus->posX += advance;
            }
            text += 2;
        } else {
            text = func_00125528(text, &glyph);
            if (glyph.index >= 0) {
                if (work->cur.flags & 0x1000) {
                    if (wrapX < focus->posX + (f32)glyph.width * ((f32)scale * (1.0f / 4096.0f))) {
                        func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
                    }
                }
                step = (f32)scale * (1.0f / 4096.0f);
                texture = glyph.slot->info->textures[glyph.index];
                prim = func_00125E20(work, focus->posX, focus->posY, texture, &glyph, color, step);
                if (prim != NULL && (work->cur.flags & 0x400)) {
                    shadowX = focus->posX + step + 0.25;
                    shadowY = focus->posY + step + 0.5f;
                    alpha = color.a;
                    prim->unkE++;
                    shadowPtr = &shadow;
                    memset(shadowPtr, 0, sizeof(shadow));
                    shadow.a = alpha;
                    func_00125E20(work, shadowX, shadowY, texture, &glyph, shadow, step);
                }
                gap = work->cur.canning;
                if (spacing != NULL) {
                    gap = *spacing++;
                }
                count++;
                focus->posX += (f32)(glyph.width + gap) * ((f32)scale * (1.0f / 4096.0f));
                func_001258E0((f32)glyph.height * ((f32)scale * (1.0f / 4096.0f)));
            }
        }
        if (!newLine) {
            if (focus->posX < minX) {
                minX = focus->posX;
            }
            if (maxX < focus->posX) {
                maxX = focus->posX;
            }
            if (disp->lineTop < minY) {
                minY = disp->lineTop;
            }
            if (maxY < disp->lineBottom) {
                maxY = disp->lineBottom;
            }
            if (disp->lineTop < disp->top) {
                disp->top = disp->lineTop;
            }
            if (disp->bottom < disp->lineBottom) {
                disp->bottom = disp->lineBottom;
            }
        }
        if (disp->left > focus->posX) {
            disp->left = focus->posX;
        }
        if (disp->right < focus->posX) {
            disp->right = focus->posX;
        }
    }
    disp->charCount = count;
    return maxX - minX;
}
