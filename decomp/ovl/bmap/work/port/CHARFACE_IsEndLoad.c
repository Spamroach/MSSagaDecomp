#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00586600;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00586600 == 0;
}
