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
extern s32 D_003B3930[8];
/* code */
/* Advances LCG stream `stream` and returns its new value. */
s32 func_0010DF60(s32 stream)
{
    return D_00437DD0.lcg[stream] = D_00437DD0.lcg[stream] * D_003B3930[stream & 7] + 1;
}
