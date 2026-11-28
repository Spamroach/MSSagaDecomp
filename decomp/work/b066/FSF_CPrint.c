#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern f32 func_00124360(char *text, s32 mode);
extern s32 vsprintf(char *buf, const char *fmt, char *args);
extern char D_00443308[];
/* EE (EABI) va_start for a function with `named` register arguments: the remaining argument
 * registers ($a0-$t3, 8 bytes each) are saved just below the stack arguments. */
#define FSF_VA_START(ap, last, named) ((ap) = (char *)__builtin_next_arg(last) - (8 - (named)) * 8)
/* code */
/* printf-style text output with a draw mode; returns the text width (0 when no font is selected). */
f32 FSF_CPrint(s32 mode, const char *fmt, ...)
{
    char *args;

    if (D_004431E0.cur.font == 0xFF) {
        return 0.0f;
    }
    FSF_VA_START(args, fmt, 2);
    vsprintf(D_00443308, fmt, args);
    return func_00124360(D_00443308, mode);
}
