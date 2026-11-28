#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_006539CC;
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
/* code */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_0057AB98(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_006539CC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_006539CC);
        D_006539CC = NULL;
        return 1;
    }
    return 0;
}
