#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_00518B08(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}
