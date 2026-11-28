#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00286074;
/* code */
/* Deletes the battle-effect load task. */
s32 LDBE_TaskClose(void)
{
    SYS_DelTask(D_00286074);
    D_00286074 = 0;
    return 1;
}
