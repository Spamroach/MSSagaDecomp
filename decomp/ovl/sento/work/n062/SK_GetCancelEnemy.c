#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005EC5B8;
/* code */
/* Returns the bit mask of enemies whose action was cancelled this turn. */
s32 SK_GetCancelEnemy(void)
{
    return D_005EC5B8;
}
