#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern u32 func_005794A0(u32 value, u16 bits);
/* code */
/* Unsigned field where all bits set means "no value" (0xFFFFFFFF). */
u32 func_005794F8(u32 value, u16 bits)
{
    u32 i;
    s32 valid = 0;

    for (i = 0; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFF;
    }
    return func_005794A0(value, bits);
}
