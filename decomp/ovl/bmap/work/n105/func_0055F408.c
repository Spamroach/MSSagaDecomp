#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
/* code */
/* Event task: waits until all effect materials are loaded, then ends. */
void func_0055F408(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(-1) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
