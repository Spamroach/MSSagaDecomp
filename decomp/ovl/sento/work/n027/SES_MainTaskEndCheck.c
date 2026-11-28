#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD8F8;
/* code */
/* Returns whether the battle-scene main task has ended. */
s32 SES_MainTaskEndCheck(void)
{
    return D_005DD8F8 != 0;
}
