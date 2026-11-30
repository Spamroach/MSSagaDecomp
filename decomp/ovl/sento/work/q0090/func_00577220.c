#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Finds the first clear bit in the 128-bit use mask D_005F9EE0 and returns its id (0x632 + bit), or -1. */
s16 func_00577220(void)
{
    s32 found = 0;
    s32 word;
    s32 bit;
    u32 mask;

    for (word = 0; word < 4; word++) {
        mask = 1;
        for (bit = 0; bit < 32; bit++, mask <<= 1) {
            if (!(D_005F9EE0[word] & mask)) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
    }
    if (found == 1) {
        return word * 32 + bit + 0x632;
    }
    return -1;
}
