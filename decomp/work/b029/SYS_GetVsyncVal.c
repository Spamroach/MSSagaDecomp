#include "common.h"
#include "game_decls.h"
/* decls */
extern volatile s32 D_00442CC8;
/* code */
/* Returns the vsync wake-up interval value. */
s32 SYS_GetVsyncVal(void)
{
    return D_00442CC8;
}
