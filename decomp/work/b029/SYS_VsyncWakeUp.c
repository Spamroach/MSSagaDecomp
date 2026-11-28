#include "common.h"
#include "game_decls.h"
/* decls */
extern volatile s32 D_00442CC8;
/* code */
/* Sets the vsync wake-up interval value. */
void SYS_VsyncWakeUp(s32 val)
{
    D_00442CC8 = val;
}
