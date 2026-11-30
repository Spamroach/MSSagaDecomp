#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Maps a number to a table index from its digit count and last digit (never 0). */
s32 func_00585220(s32 value)
{
    s32 digits = WINCMN_GetKetasu(value) - 1;
    s32 width = digits * 9 + value % 10;

    if (width == 0) {
        width = 1;
    }
    return width;
}
