#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_006539D0;
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
/* code */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 func_0057B380(void)
{
    McCheckWork *work = (McCheckWork *)D_006539D0->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_006539D0);
        D_006539D0 = NULL;
        return 1;
    }
    return 0;
}
