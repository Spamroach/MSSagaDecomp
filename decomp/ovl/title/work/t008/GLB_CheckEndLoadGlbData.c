#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543928;
/* code */
/* Returns 1 (and deletes the loader task) once the global data load task has finished. */
s32 GLB_CheckEndLoadGlbData(void)
{
    Task *task = D_00543928;

    if (task->state[1] != 1) {
        return 0;
    }
    SYS_DelTask(task);
    return 1;
}
