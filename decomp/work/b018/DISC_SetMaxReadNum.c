#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003D7940;
/* code */
/* Sets the maximum number of simultaneous disc reads (1..10); returns -1 when out of range. */
s32 DISC_SetMaxReadNum(s32 num)
{
    if ((u32)(num - 1) < 10) {
        D_003D7940 = num;
        return 0;
    }
    return -1;
}
