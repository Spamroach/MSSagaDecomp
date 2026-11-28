#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns a random number in [0, range). */
s32 func_00520BD0(s32 range)
{
    if (range <= 0x100) {
        return ((RND_Godo0() >> 8) * range) >> 24;
    }
    return (s32)((RND_Godo0() >> 16) * range) >> 16;
}
