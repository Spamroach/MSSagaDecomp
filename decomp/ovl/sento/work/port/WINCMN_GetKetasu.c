#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Returns the number of decimal digits of a value. */
s32 WINCMN_GetKetasu(s32 value)
{
    s32 digits = 1;

    for (;;) {
        value /= 10;
        if (value == 0) {
            break;
        }
        digits++;
    }
    return digits;
}
