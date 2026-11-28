#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern s32 D_00597150;
/* code */
/* Event task: waits until effect material 3 is loaded, then clears D_00597150 and ends. */
void func_0055FF10(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(3) != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
        D_00597150 = 0;
    }
}
