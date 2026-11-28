#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00543B10;
/* code */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 MCK_McCheckIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00543B10->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00543B10);
        D_00543B10 = NULL;
        return 1;
    }
    return 0;
}
