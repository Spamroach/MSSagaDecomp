#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Sign-extends a "bits" wide field. */
u32 func_00517888(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    if (value >> (bits - 1) == 1) {
        mask = mask >> bits << bits;
        value |= mask;
    }
    return value;
}
