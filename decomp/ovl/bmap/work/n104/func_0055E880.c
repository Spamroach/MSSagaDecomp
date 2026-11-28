#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 FMAP_CreateObjStatAll(void);
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern void EVPF_PachiReset(void);
/* code */
/* Event task: waits until map objects, ADX data and effect materials are loaded, then resets the pachi effect and ends. */
void func_0055E880(Task *task)
{
    EvfTaskWork *work;
    s32 done;

    if (FMAP_CreateObjStatAll() == 0) {
        done = SNDDRV_ReadAdxDataEndChk();
        if (done == 1 && MEFFECT_SozaiGetStat(-1) == done) {
            work = (EvfTaskWork *)task->state;
            EVPF_PachiReset();
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
    }
}
