#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 EVMF_SetMsg(s32 msg);
/* code */
/* Event task: shows the message until it is closed, then frees its event slot and ends. */
void func_005539B8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EVMF_SetMsg(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
