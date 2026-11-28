#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Random integer in [min, max] (min itself when the range is empty). */
s32 BLGF_Rand(s32 min, s32 max)
{
    if (min >= max) {
        return min;
    }
    return (RND_Godo0() >> 1) % (u32)(max - min + 1) + min;
}
