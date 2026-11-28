#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffFadeWork { s32 mode; s32 alpha; s32 done; } StaffFadeWork;
extern Task *D_00519D8C;
/* code */
/* Returns 1 once the staff-roll fade has finished. */
s32 func_00518068(void)
{
    return ((StaffFadeWork *)D_00519D8C->state)->done == 1;
}
