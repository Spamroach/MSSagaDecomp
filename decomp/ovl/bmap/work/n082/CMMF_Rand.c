#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns a random number in the inclusive range [lo, hi]. */
s32 CMMF_Rand(s32 lo, s32 hi)
{
    return (RND_Godo0() >> 1) % (u32)(hi - lo + 1) + lo;
}
