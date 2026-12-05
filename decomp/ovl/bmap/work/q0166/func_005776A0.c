#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsfPgcurAnim { s32 unk0; s8 type; u8 pad5[0xB]; MsfPgcurObj *obj; u8 pad14[0x10]; f32 speed; s16 amp; u16 frame; } MsfPgcurAnim;
typedef struct MsfMsgContext { s32 msg; s32 camera; void *list[4]; s32 listCount; void *insertCallBack; u8 pad20[0xC]; u32 flags; s32 text; u8 pad34[8]; s16 baseX; s16 baseY; s16 offsetX; s16 offsetY; u8 pad44[2]; s16 unk46; f32 unk48; f32 speed; u8 pad50[0x1C]; f32 curSpeed; f32 fadeIn; f32 fadeOut; u8 pad78[4]; s16 autoTrigger[2][2]; u8 pad84[2]; s16 lineGap; s16 unk88; s16 unk8A; u8 pad8C[0xC]; u16 lineHeight; u16 fontWAS; u8 pad9C[8]; u8 *unkA4; u8 padA8[4]; s16 unkAC; u8 padAE[0x5A]; u8 *unk108; f32 unk10C; s16 unk110; s16 unk112; u8 pad114[8]; char spkTag[8]; u8 pad124[0x60]; u32 attr; s16 unk188; s16 unk18A; s16 regionX; s16 regionY; s16 regionW; s16 regionH; u16 regionFlag; u8 pad196[0xE]; s16 posX; s16 posY; u16 unk1A8; u8 pad1AA[0x1E]; u8 font; u8 pad1C9[3]; s8 spaceX; s8 spaceY; u8 tabSize; u8 pad1CF; union { u8 unk1D0; u16 priority; }; u8 pad1D2[2]; u16 unk1D4; u8 pad1D6[0xA]; MsfColor color; s32 trigger[9]; MsfMsgAnim anim; MsfPgcurAnim pgcur; MsfPgcurAnim edcur; MsfPgcurAnim slcur; } MsfMsgContext;
extern s32 func_00576DE0(MsfMsgContext *ctx, u8 *text, s32 printable, s32 len, s32 *column, s32 *width);
extern s32 func_00576F90(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 prev, s32 x);
extern char D_005A5A20[];
extern s32 func_00577590(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks);
typedef s32 (*MsfInsertFunc)(s32 msg, s32 text, s32 code, s32 index, u8 **str);
extern char D_00657950[];
/* code */
/* Lays out message text up to `endCode` (or 0xFF): counts lines and returns the widest line (at most 0x1EA), or the character at letter index `endCode & 0x7FFFFFFF` when the sign bit is set. */
s32 func_005776A0(MsfMsgContext *ctx, u8 *text, s32 endCode, s32 *linesOut, void *unused, s32 *indent, u8 **end)
{
    u8 buf[16];
    u8 *str;
    s32 len;
    s32 prev;
    s32 x;
    u8 *out;
    u32 c;
    u32 next;
    s32 n;
    s32 w;
    s32 limit;
    s32 extra;
    s32 lines;
    s32 page;
    s32 prevPage;
    s32 maxLines;
    s32 total;
    s32 insertIdx;
    s32 maxWidth;
    s32 counting;
    s32 count;
    s32 noCursor;
    s32 breakLine;
    s32 r;

    count = 0;
    maxLines = 0;
    prev = 0;
    insertIdx = 0;
    x = 0;
    maxWidth = 0;
    counting = 0;
    noCursor = 0;
    breakLine = 0;
    if (indent != NULL) {
        *indent = 0;
    }
    total = 0;
    page = 0;
    lines = 1;
    while (1) {
        c = *text;
        if (end != NULL) {
            *end = text;
        }
        if (c >= 0xE9) {
            if (c == endCode || c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 0xC;
                break;
            case 0xFB:
                text += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                text += 4;
                break;
            case 0xF6:
                if (linesOut != NULL && ctx->insertCallBack != NULL) {
                    r = ((MsfInsertFunc)ctx->insertCallBack)(ctx->msg, ctx->text, text[0] | (text[1] << 8), insertIdx++, &str);
                    out = (u8 *)D_00657950;
                    if (r == 1) {
                        sprintf((char *)out, D_005A5A20, *(s32 *)str);
                        str = out;
                    } else if (r != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        n = func_00577590(ctx, str, out, prev, &len, 0);
                        total += n;
                        if (counting) {
                            count += n;
                        }
                        if (n != 0 && (endCode & 0x80000000) && total - n == (endCode & 0x7FFFFFFF)) {
                            if (len == 1) {
                                return str[0];
                            }
                            return (str[0] << 8) | str[1];
                        }
                        w = func_00576DE0(ctx, str, n, len, &prev, &x);
                        out += len;
                        str += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, str - len, out, prev, x)) {
                            *out++ = '\n';
                            goto new_line;
                        }
                        if (ctx->attr & 0x10000000) {
                            limit = x;
                            if (page == 0 && indent != NULL) {
                                limit += *indent;
                            } else if ((ctx->attr & 0x1000) && indent != NULL) {
                                limit += *indent;
                            }
                            if (ctx->unk1A8 < limit) {
                                limit -= w;
                                if (maxWidth < limit) {
                                    maxWidth = limit;
                                    if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                                        *indent = 0;
                                    }
                                }
                                x = w;
                                str -= len;
                                out -= len;
                            new_line:
                                prev = 0;
                                lines++;
                                x = 0;
                            }
                        }
                    }
                }
                goto skip_arg;
            case 0xF3:
            case 0xF4:
                text += 1;
                noCursor = 1;
                break;
            case 0xFE:
                lines++;
                /* fallthrough */
            case 0xFD:
                prev = 0;
                x = 0;
                break;
            case 0xF2:
                if (indent != NULL) {
                    *indent = 10;
                }
                count = 0;
                counting = 1;
                break;
            case 0xF1:
                counting = 0;
                break;
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
                text += 1;
                break;
            }
        } else {
            out = buf;
            n = func_00577590(ctx, text, out, prev, &len, 0);
            total += n;
            if (counting) {
                count += n;
            }
            if (n != 0 && endCode < 0 && total - n == (endCode & 0x7FFFFFFF)) {
                if (len == 1) {
                    return text[0];
                }
                return (text[0] << 8) | text[1];
            }
            w = func_00576DE0(ctx, text, n, len, &prev, &x);
            text += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, text - len, out, prev, x)) {
                breakLine = 1;
                *out = '\n';
            } else if (ctx->attr & 0x10000000) {
                limit = x;
                if (page == 0 && indent != NULL) {
                    limit += *indent;
                } else if ((ctx->attr & 0x1000) && indent != NULL) {
                    limit += *indent;
                }
                if (ctx->unk1A8 < limit) {
                    limit -= w;
                    if (maxWidth < limit) {
                        maxWidth = limit;
                        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                            *indent = 0;
                        }
                    }
                    lines++;
                    prev = 0;
                    x = 0;
                    text -= len;
                }
            }
        }
        extra = 0;
        next = *text;
        if (ctx->edcur.type != -1 && !noCursor && (next == 0xFF || next == 0xFD)) {
            x += 0x12;
        }
        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
            extra = *indent;
        }
        if (maxWidth + extra < x) {
            maxWidth = x;
            if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                *indent = 0;
            }
        }
        prevPage = page;
        if (ctx->unk46 < lines) {
            lines = ctx->unk46;
            page++;
        }
        maxLines = (maxLines < lines) ? lines : maxLines;
        if (c == 0xFD) {
            lines = 1;
            page++;
        }
        if (ctx->attr & 0x1000) {
            if (count != 0 && page != prevPage) {
                lines = 2;
            }
        }
        if (breakLine) {
            prev = 0;
            breakLine = 0;
            lines++;
            x = 0;
        }
    }
    if (linesOut != NULL) {
        *linesOut = maxLines;
    }
    return (maxWidth < 0x1EB) ? maxWidth : 0x1EA;
}
