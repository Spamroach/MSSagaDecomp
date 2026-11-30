#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 func_00576F90(void);
/* code */
/* Finds a free texture dictionary handle in the effect texture bitmap (first handle 0x114); -1 if all are used. */
s16 func_00576F90(void)
{
    s32 found = 0;
    s32 i;
    s32 bit;
    u32 mask;

    for (i = 0; i < 4; i++) {
        mask = 1;
        for (bit = 0; bit < 32; bit++) {
            if (!(D_005F9ED0[i] & mask)) {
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
        return i * 32 + bit + 0x114;
    }
    return -1;
}
