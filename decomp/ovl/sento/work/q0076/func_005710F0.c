#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 when the first or the fifth enemy is dead. */
s32 func_005710F0(void)
{
    u8 dead[8];

    SES_GetEnemyDeadInfo(dead);
    if (dead[0] == 0 && dead[4] == 0) {
        return 0;
    }
    return 1;
}
