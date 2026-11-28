#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 EvList_GetFloorNo(void);
extern void EvList_Close(void);
/* code */
/* Event task: waits for the floor list to close, stores the chosen floor (0 if cancelled) in event variable 7, then ends. */
void func_0055ECC8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EvList_GetStat() == 2) {
        EvtSetHensu(7, EvList_GetPressButton() == 1 ? EvList_GetFloorNo() : 0);
        EvList_Close();
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
