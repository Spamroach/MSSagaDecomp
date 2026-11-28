#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern void EVMF_SetTrigger(s32 id, s32 value);
extern s32 D_0059714C;
/* code */
/* Event task: waits until the sound has stopped, fires trigger 0 once, then ends. */
void func_0055EE78(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat;

    stat = SNDDRV_GetStat(work->unk8);
    if (stat == 4 || stat == 0) {
        if (D_0059714C == 0) {
            EVMF_SetTrigger(0, 1);
            D_0059714C = -1;
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
