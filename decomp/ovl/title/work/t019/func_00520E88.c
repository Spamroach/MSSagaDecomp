#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
extern Task *D_005450CC;
/* code */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00520E88(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_005450CC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_005450CC);
        D_005450CC = NULL;
        return 1;
    }
    return 0;
}
