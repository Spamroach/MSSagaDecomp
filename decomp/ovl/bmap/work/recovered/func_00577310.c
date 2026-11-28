#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, s32 code, s32 index, u8 **out);
extern s32 func_00577590(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks);
extern s32 func_00576DE0(MsfMsgContext *ctx, u8 *text, s32 visible, s32 len, s32 *pos, s32 *width);
extern s32 func_00576F90(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 pos, s32 width);
extern s32 func_00576D50(MsfMsgContext *ctx, u8 *text, s32 *line);
extern s32 func_005776A0(MsfMsgContext *ctx, s32 text, s32 count, s32 *lines, s32 *font, s32 *width, s32 *end);

/* code */
/* Expands an insert code (text[0..1]) through the insert callback into buf, wrapping lines; returns the end of the written text. */
u8 *func_00577310(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 limit, s32 index, s32 *count, s32 *blanks, s32 *column, s32 *width, s32 *line, s32 *full)
{
    u8 *str;
    u8 *cursor;
    s32 len;
    s32 result;
    s32 printable;
    s32 charWidth;
    s32 lineWidth;
    MsfInsertCallBack callBack;

    if (full != NULL) {
        *full = 0;
    }
    callBack = (MsfInsertCallBack)ctx->insertCallBack;
    if (callBack == NULL) {
        return buf;
    }
    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index, &str);
    text += 2;
    if (result == 1) {
        sprintf(buf, "%d", *(s32 *)str);
        str = buf;
    } else if (result != 0) {
        goto end;
    }
    cursor = str;
    while (*cursor != 0) {
        printable = func_00577590(ctx, cursor, buf, *column, &len, blanks);
        *count += printable;
        charWidth = func_00576DE0(ctx, str, printable, len, column, width);
        buf += len;
        str += len;
        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, str - len, buf, *column, *width) != 0) {
            *buf++ = '\n';
            goto newline;
        }
        if (ctx->attr & 0x10000000) {
            lineWidth = *width;
            if (ctx->unk8A != 0) {
                lineWidth += 10;
            }
            if (ctx->unk1A8 < lineWidth) {
                *width = charWidth;
                str -= len;
                buf -= len;
        newline:
                *column = 0;
                *width = 0;
                if (func_00576D50(ctx, str, line) == 0) {
                    if (*count >= ctx->unk88) {
                        ctx->flags |= 0x10000000;
                        if (func_005776A0(ctx, (s32)text, 0xFF, NULL, NULL, NULL, NULL) == 0) {
                            return buf;
                        }
                        ctx->unkA4 = text;
                        ctx->unk18A = 1;
                    }
                    if (full != NULL) {
                set_full:
                        *full = 1;
                    }
                    break;
                }
            }
        }
        cursor = str;
        if (*count >= limit && full != NULL) {
            goto set_full;
        }
    }
end:
    return buf;
}
