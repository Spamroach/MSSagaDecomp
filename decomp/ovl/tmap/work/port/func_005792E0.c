#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Keeps only the low "bits" bits of a word. */
u32 func_005792E0(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}
