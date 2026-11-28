#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

typedef s32 (*MsfInsertCallBack)(s32 msg, s32 text, s32 code, s32 index, u8 **out);
extern s32 func_00577210(u8 c0, u8 c1);
extern s32 func_00577590(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks);
extern s32 func_00576DE0(MsfMsgContext *ctx, u8 *text, s32 visible, s32 len, s32 *pos, s32 *width);
extern s32 func_00576F90(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 pos, s32 width);

/* code */
/* After a line-break candidate at text, measures the following characters up to the next break point; returns 1 if they would overflow the line width. */
s32 func_00576F90(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 column, s32 width)
{
    u8 tmp[16];
    u8 *str;
    s32 len;
    s32 index;
    s32 printable;
    u8 c;
    MsfInsertCallBack callBack;
    s32 result;

    index = 0;
    if (column == 0) {
        return 0;
    }
    len = func_00577210(text[0], text[1]);
    if (len == 0) {
        return 0;
    }
    text += len;
    for (;;) {
        c = *text;
        if (c >= 0xE9) {
            if (c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 12;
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
                callBack = (MsfInsertCallBack)ctx->insertCallBack;
                if (callBack != NULL) {
                    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index++, &str);
                    if (result == 1) {
                        sprintf(buf, "%d", *(s32 *)str);
                        str = buf;
                    } else if (result != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        printable = func_00577590(ctx, str, buf, column, &len, NULL);
                        func_00576DE0(ctx, str, printable, len, &column, &width);
                        buf += len;
                        str += len;
                        if (ctx->attr & 0x10000000) {
                            register s32 used __asm__("$3") = width;
                            __asm__ ("" : "+r"(used));
                            if (ctx->unk1A8 < used) {
                                return 1;
                            }
                        }
                        if (func_00577210(str[-len], str[1 - len]) != 0) {
                            return 0;
                        }
                    }
                }
                /* fall through */
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
            case 0xF3:
            case 0xF4:
                text += 1;
                break;
            case 0xFD:
            case 0xFE:
                return 0;
            }
        } else {
            printable = func_00577590(ctx, text, tmp, column, &len, NULL);
            func_00576DE0(ctx, text, printable, len, &column, &width);
            text += len;
            buf = tmp + len;
            if (ctx->attr & 0x10000000) {
                register s32 used __asm__("$3") = width;
                __asm__ ("" : "+r"(used));
                if (ctx->unk1A8 < used) {
                    return 1;
                }
            }
            if (func_00577210(text[-len], text[1 - len]) != 0) {
                return 0;
            }
        }
    }
    return 0;
}
