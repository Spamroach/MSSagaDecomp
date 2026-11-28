#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
extern s32 D_00519D80;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 STAFF_StaffrollIsEnd(void)
{
    return D_00519D80 == 0;
}
