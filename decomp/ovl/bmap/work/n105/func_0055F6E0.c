#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 FMAP_IventStatToujyo(s16 msNo);
/* code */
/* Event task: waits until the MS work->unk8 has finished its entrance, then ends. */
void func_0055F6E0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatToujyo((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
