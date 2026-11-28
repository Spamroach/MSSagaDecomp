#include "common.h"
#include "game_decls.h"
/* decls */
/* Random number generator state: 15 small LCG streams, then a 521-word lagged-Fibonacci table. */
typedef struct RndWork {
    s32 lcg[15];
    u32 index;
    u32 table[521];
} RndWork;
extern RndWork D_00437DD0;
/* code */
/* Returns the generator state buffer and its size (for saving). */
s32 RND_GetBuf(void **buf)
{
    *buf = &D_00437DD0;
    return sizeof(RndWork);
}
