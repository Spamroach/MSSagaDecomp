#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0063244C;
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
/* code */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00549AD8(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_0063244C->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_0063244C);
        D_0063244C = NULL;
        return 1;
    }
    return 0;
}
