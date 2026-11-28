#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00621000;
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
/* code */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00621000->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00621000);
        D_00621000 = NULL;
        return 1;
    }
    return 0;
}
