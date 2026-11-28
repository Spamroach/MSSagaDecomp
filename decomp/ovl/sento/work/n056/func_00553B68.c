#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
/* code */
/* Event task: waits until the BGM is playing (state 4) or stopped, then frees its event slot and ends. */
void func_00553B68(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat = SNDDRV_GetStat(work->unk8);

    if (stat == 4 || stat == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
