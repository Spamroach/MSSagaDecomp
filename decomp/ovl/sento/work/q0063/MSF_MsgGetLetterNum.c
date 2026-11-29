#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 MSF_MsgGetLetterNum(s32 msg);
/* code */
/* Counts the visible letters of the current text of message window `msg` (inserted strings included); -1 if unused. */
s32 MSF_MsgGetLetterNum(s32 msg)
{
    MsfMsgContext *ctx;
    u8 work[16];
    s32 len;
    u8 *str;
    u8 *buf;
    u8 *p;
    s32 count;
    s32 hidden = 0;
    s32 insertNo = 0;
    u32 c;
    s32 n;
    s32 ret;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    p = ctx->textPtr;
    count = 0;
    while (1) {
        c = *p;
        if (c >= 0xE9) {
            if (c == 0xFF || c == 0xFD) {
                break;
            }
            p++;
            switch (c) {
            case 0xFC:
                p += 12;
                break;
            case 0xFB:
                p += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                p += 4;
                break;
            case 0xF6:
                if (ctx->insertCallBack != NULL) {
                    buf = (u8 *)&D_005ECB30;
                    ret = ((MsfInsertCallBack)ctx->insertCallBack)(ctx->msg, ctx->text, p[0] | (p[1] << 8), insertNo++, &str);
                    if (ret == 1) {
                        sprintf((char *)buf, "%d", *(s32 *)str);
                        str = buf;
                    }
                    else if (ret != 0) {
                        goto skip;
                    }
                    while (*str != 0) {
                        n = func_00568F80(ctx, str, NULL, 1, &len, NULL);
                        if (!hidden) {
                            count += n;
                        }
                        str += len;
                    }
                }
            skip:
                p += 2;
                break;
            case 0xF2:
                hidden = 1;
                break;
            case 0xF1:
                hidden = 0;
                break;
            case 0xEC:
            case 0xF8:
                p += 2;
                break;
            case 0xEA:
            case 0xF3:
            case 0xF4:
                p += 1;
                break;
            }
        } else {
            n = func_00568F80(ctx, p, work, 1, &len, NULL);
            if (!hidden) {
                count += n;
            }
            p += len;
        }
    }
    return count - ctx->unk88;
}
