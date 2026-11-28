#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00538800;
/* code */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00538800->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00538800);
        D_00538800 = NULL;
        return 1;
    }
    return 0;
}
