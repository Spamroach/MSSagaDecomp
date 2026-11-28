#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern f32 func_00124360(char *text, s32 mode);
extern f32 func_00125AF8(char *text, s32 mode);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern char D_00443308[];
/* code */
/* Prints a number; flags 0x8000 = add a newline, 0x2000 = group digits with commas, 0x4000 = alternate output. */
f32 FSF_PrintNum(s32 value, u16 flags)
{
    FsfCurrent *cur = &D_004431E0.cur;
    char *buf = D_00443308;
    s32 newline;
    s32 pos;
    s32 commas;
    s32 digits;
    u8 c;

    if (cur->font == 0xFF || ((flags & 0x4000) && cur->unk2A == 0)) {
        return 0.0f;
    }
    {
        char fmt[4] = "%d";

        newline = 0;
        if (flags & 0x8000) {
            fmt[3] = '\0';
            fmt[2] = '\n';
            newline = 1;
        }
        sprintf(buf, fmt, value);
    }
    if (flags & 0x2000) {
        pos = strlen(buf);
        commas = (pos - newline - 1) / 3;
        digits = 3;
        while (commas > 0) {
            c = buf[pos];
            buf[pos + commas] = c;
            if (c != '\0' && c != '\n') {
                if (--digits == 0) {
                    commas--;
                    digits = 3;
                    buf[pos + commas] = ',';
                }
            }
            pos--;
        }
    }
    if (!(flags & 0x4000)) {
        return func_00124360(buf, 0);
    }
    return func_00125AF8(buf, flags >> 15);
}
