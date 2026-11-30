#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 func_005770D0(void);
/* code */
/* Finds a free particle handle in the effect particle bitmap; -1 if all are used. */
s16 func_005770D0(void)
{
    s32 found = 0;
    s32 i;
    s32 bit;
    u32 mask;

    for (i = 0; i < 4; i++) {
        mask = 1;
        for (bit = 0; bit < 32; bit++) {
            if (!(D_005F9F00[i] & mask)) {
                found = 1;
                break;
            }
            mask <<= 1;
        }
        if (found == 1) {
            break;
        }
    }
    if (found == 1) {
        return i * 32 + bit;
    }
    return -1;
}
