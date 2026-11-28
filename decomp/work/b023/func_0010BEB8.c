#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003D78C0[10];
/* code */
/* Claims the first free read id (of 10); returns it or -1. */
s32 func_0010BEB8(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_003D78C0[i] == 0) {
            D_003D78C0[i] = 1;
            return i;
        }
    }
    return -1;
}
