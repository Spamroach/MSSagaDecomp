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
/* Regenerates the 521-word lagged-Fibonacci table (x[i] ^= x[i-32]). */
void func_0010DFA0(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        D_00437DD0.table[i] ^= D_00437DD0.table[i + 489];
    }
    for (i = 32; i < 521; i++) {
        D_00437DD0.table[i] ^= D_00437DD0.table[i - 32];
    }
}
