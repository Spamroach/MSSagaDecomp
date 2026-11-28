#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 when the two strings are equal, else 0. */
s32 func_0051F8A0(u8 *a, u8 *b)
{
    u8 c;

    do {
        c = *a++;
        if (c != *b) {
            return 0;
        }
        b++;
    } while (c != 0);
    return 1;
}
