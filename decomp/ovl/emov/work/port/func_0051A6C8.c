#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00537AD0;
/* code */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 func_0051A6C8(void)
{
    McCheckWork *work = (McCheckWork *)D_00537AD0->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00537AD0);
        D_00537AD0 = NULL;
        return 1;
    }
    return 0;
}
