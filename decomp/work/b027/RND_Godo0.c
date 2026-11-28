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
/* Advances LCG stream 0. */
void RND_Godo0(void)
{
    D_00437DD0.lcg[0] = D_00437DD0.lcg[0] * 0x10DCD + 1;
}
