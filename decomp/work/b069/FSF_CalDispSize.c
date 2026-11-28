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
extern s32 D_004432B4;
extern FsfDrawState D_004431E4;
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
extern FsfDrawState D_00443158;
extern FsfDispRange D_004431A8;
extern FsfDispRange D_0044327C;
extern char D_00443308[];
extern s32 vsprintf(char *buf, const char *fmt, char *args);
extern char *func_00125528(char *text, FsfGlyph *glyph);
extern void func_00124C38(f32 lineStartX, f32 scale);
extern void func_00125DD0(f32 height);
/* EE (EABI) va_start for a function with `named` register arguments: the remaining argument
 * registers ($a0-$t3, 8 bytes each) are saved just below the stack arguments. */
#define FSF_VA_START(ap, last, named) ((ap) = (char *)__builtin_next_arg(last) - (8 - (named)) * 8)
/* code */
/* Measures printf-style text without drawing it: width, height and character count; returns 1 if it fits the focus width. */
s32 FSF_CalDispSize(f32 *width, f32 *height, s32 *chars, const char *fmt, ...)
{
    FsfDrawWork *work = (FsfDrawWork *)&D_004431E4;
    FsfFocus *focus = &work->cur.focus;
    FsfDispRange *disp = &work->disp;
    FsfGlyph glyph;
    char *args;
    u8 *text;
    u8 *tagStart;
    s32 scale;
    s32 count;
    s32 newLine;
    s32 afterBreak;
    s32 i;
    s32 originX;
    s32 column;
    u8 spaceWidth;
    u8 c;
    f32 zoom;
    f32 lineStartX;
    f32 wrapX;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 step;
    f32 advance;

    count = 0;
    if (work->cur.unk30 == 0xFF) {
        if (width != NULL) {
            *width = 0.0f;
        }
        if (height != NULL) {
            *height = 0.0f;
        }
        if (chars != NULL) {
            *chars = 0;
        }
        return 0;
    }
    D_00443158 = work->cur;
    D_004431A8 = *disp;
    FSF_VA_START(args, fmt, 4);
    vsprintf(D_00443308, fmt, args);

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
    if (disp->unk10 < 0) {
        disp->lineTop = focus->posY;
        disp->unk10 = D_004432B4;
        disp->lineBottom = focus->posY + work->cur.size * zoom;
    }

    text = (u8 *)D_00443308;
    while ((c = *text) != 0) {
        newLine = 0;
        if (c == '<') {
            tagStart = text;
            text = func_00124CC8(text, &D_004432B8);
            c = *text;
            if (D_004432B8.changed == 1) {
                scale = work->cur.zoom * work->cur.scale * 4096.0f;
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
                D_0044327C.unk10 = -1;
            }
        } else if (c == '\t') {
            text++;
            step = (f32)work->cur.spaceSizeAS * ((f32)scale * (1.0f / 4096.0f));
            column = (focus->posX - lineStartX) / step + 0.5f;
            focus->posX += step * (f32)(work->cur.tabSize - column % work->cur.tabSize);
        } else if (c == ' ') {
            spaceWidth = work->cur.spaceSizeAS;
            if (work->cur.flags & 0x8000) {
                spaceWidth = work->cur.spaceSizeSJ;
            }
            afterBreak = 0;
            advance = (f32)(spaceWidth + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                /* spaces count unless they start a wrapped line */
                count++;
                focus->posX += advance;
            }
            text++;
        } else if (c == 0x81 && text[1] == 0x40) {
            afterBreak = 0;
            advance = (f32)(work->cur.spaceSizeSJ + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
            if (count != 0 && (text[-1] == '\n' || text[-1] == '\r')) {
                afterBreak = 1;
            }
            if ((work->cur.flags & 0x1000) && wrapX < focus->posX + advance) {
                func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
            } else if (afterBreak || !(work->cur.flags & 0x1000) || focus->posX != lineStartX) {
                /* spaces count unless they start a wrapped line */
                count++;
                focus->posX += advance;
            }
            text += 2;
        } else {
            text = (u8 *)func_00125528((char *)text, &glyph);
            if (glyph.index >= 0) {
                if (work->cur.flags & 0x1000) {
                    if (wrapX < focus->posX + (f32)glyph.width * ((f32)scale * (1.0f / 4096.0f))) {
                        func_00124C38(lineStartX, (f32)scale * (1.0f / 4096.0f));
                    }
                }
                count++;
                focus->posX += (f32)(glyph.width + work->cur.canning) * ((f32)scale * (1.0f / 4096.0f));
                func_00125DD0((f32)glyph.height * ((f32)scale * (1.0f / 4096.0f)));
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
        }
    }

    work->cur = D_00443158;
    *disp = D_004431A8;
    if (width != NULL) {
        *width = maxX - minX;
    }
    if (height != NULL) {
        *height = maxY - minY;
    }
    if (chars != NULL) {
        *chars = count;
    }
    if ((f32)(focus->x + focus->width - originX) * work->cur.zoom + (f32)originX < maxX) {
        return 0;
    }
    return 1;
}
