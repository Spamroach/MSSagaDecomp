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
extern void func_0010DFA0(void);
/* code */
/* Returns the next word of the lagged-Fibonacci table, regenerating it when exhausted. */
u32 RND_M(void)
{
    if (++D_00437DD0.index >= 521) {
        func_0010DFA0();
        D_00437DD0.index = 0;
    }
    /* table[index], written relative to the start of the work area as the original does */
    return D_00437DD0.lcg[D_00437DD0.index + 16];
}
