#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 FMAP_statMoveModel(s16 id);
/* code */
/* Event task: waits until the model stops moving, then ends. */
void func_0055E918(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statMoveModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
