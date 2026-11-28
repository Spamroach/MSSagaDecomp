#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 vsprintf(char *buf, const char *fmt, char *args);
extern char D_00443308[];
extern char D_00443708[];
extern f32 func_00125AF8(char *line, s32 mode);
/* EE (EABI) va_start for a function with `named` register arguments: the remaining argument
 * registers ($a0-$t3, 8 bytes each) are saved just below the stack arguments. */
#define FSF_VA_START(ap, last, named) ((ap) = (char *)__builtin_next_arg(last) - (8 - (named)) * 8)
/* code */
/* printf-style text output split into lines at CR/LF; returns the widest line's width.
 * The do/while (0) around the formatting step and the goto into the loop are both needed for the match:
 * the first keeps the original order of the two instructions before the loop, the second its shape. */
f32 FSF_PrintRegion(const char *fmt, ...)
{
    FsfCurrent *cur = (FsfCurrent *)&D_004431E4;
    char *args;
    u8 *src;
    u8 *dst;
    u8 c;
    f32 width;
    f32 lineWidth;

    width = 0.0f;
    if (cur->font != 0xFF && cur->unk2A != 0) {
        do {
            FSF_VA_START(args, fmt, 1);
            vsprintf(D_00443308, fmt, args);
            src = (u8 *)D_00443308;
            dst = (u8 *)D_00443708;
        } while (0);
        goto next;
        for (;;) {
            if (c == '\n' || c == '\r') {
                if ((c == '\n' && *src == '\r') || (c == '\r' && *src == '\n')) {
                    src++;
                }
                *dst = '\0';
                lineWidth = func_00125AF8(D_00443708, 1);
                if (width < lineWidth) {
                    width = lineWidth;
                }
                dst = (u8 *)D_00443708;
            }
        next:
            c = *dst++ = *src++;
            if (c == '\0') {
                break;
            }
        }
        lineWidth = func_00125AF8(D_00443708, 0);
        if (width < lineWidth) {
            width = lineWidth;
        }
    }
    return width;
}
