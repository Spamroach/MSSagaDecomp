#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 sntstw_pTask;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTSTW_IsEnd(void)
{
    return sntstw_pTask == 0;
}
