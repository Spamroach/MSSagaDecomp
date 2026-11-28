#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 EVMF_SetCharMsg(s32 chara, s32 msg, s32 arg2, s32 arg3);
extern void FMAP_cancelMotionModel(s16 id);
/* code */
/* Event task: shows a character message; when done, cancels the character's running motion tasks and ends. */
void func_0055EBC0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    EvfTaskWork *other;
    s32 i;

    if (EVMF_SetCharMsg(work->unkC, work->unk8, work->unk10, 1) == 0) {
        if (work->unkC != -1) {
            for (i = 0; i < 18; i++) {
                if (gEvtFuncInfo[i].state == 1) {
                    other = (EvfTaskWork *)((Task *)gEvtFuncInfo[i].unk0)->state;
                    if (other->unk0 == 13 && work->unkC == other->unk8) {
                        FMAP_cancelMotionModel(work->unkC);
                    }
                }
            }
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}
