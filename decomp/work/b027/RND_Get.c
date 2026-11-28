#include "common.h"
#include "game_decls.h"
/* decls */
extern u32 RND_M(void);
extern s32 func_0010DF60(s32 stream);
/* code */
/* Returns a random number from LCG stream `stream`, or from the main table for stream >= 15. */
s32 RND_Get(s32 stream)
{
    if (stream < 15) {
        return func_0010DF60(stream);
    }
    return RND_M();
}
