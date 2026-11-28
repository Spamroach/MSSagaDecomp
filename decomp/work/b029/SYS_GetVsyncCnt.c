#include "common.h"
#include "game_decls.h"
/* decls */
extern volatile s32 D_00442CC0;
/* code */
/* Returns the vsync counter (incremented by the vsync handler). */
s32 SYS_GetVsyncCnt(void)
{
    return D_00442CC0;
}
