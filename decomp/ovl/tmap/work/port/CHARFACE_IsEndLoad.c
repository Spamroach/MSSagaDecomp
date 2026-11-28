#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00590B78;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00590B78 == 0;
}
