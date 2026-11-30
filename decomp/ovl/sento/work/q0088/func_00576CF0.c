#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Finds the first free handle (0x73 and up) in the D_005F9EC0 bitmap; -1 when all are used. */
s16 func_00576CF0(void)
{
    s32 found = 0;
    s32 word;
    s32 bit;
    u32 mask;

    for (word = 0; word < 4; word++) {
        for (mask = 1, bit = 0; bit < 32; bit++, mask <<= 1) {
            if (!(D_005F9EC0[word] & mask)) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
    }
    if (found == 1) {
        return word * 32 + bit + 0x73;
    }
    return -1;
}
