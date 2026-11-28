#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_00518B28(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}
