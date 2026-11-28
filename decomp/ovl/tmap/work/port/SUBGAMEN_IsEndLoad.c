#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_0064FAC0;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_0064FAC0 == 0;
}
