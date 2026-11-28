#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005C80DC;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_005C80DC == 0;
}
