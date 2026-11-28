#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u32 func_005178B8(u32 value, u16 bits);
/* code */
/* Unsigned field where all bits but the lowest set means 0xFFFFFFFE; otherwise as func_005178B8. */
u32 func_00517918(u32 value, u16 bits)
{
    s32 i;
    s32 valid = value & 1;

    for (i = 1; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFE;
    }
    return func_005178B8(value, bits);
}
