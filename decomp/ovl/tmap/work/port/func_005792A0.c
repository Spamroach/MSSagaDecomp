#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_005792A0(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}
