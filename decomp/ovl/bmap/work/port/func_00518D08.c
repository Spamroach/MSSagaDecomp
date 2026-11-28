#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_00518D08(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}
