#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern s32 D_00585BBC;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00585BBC == 0;
}
