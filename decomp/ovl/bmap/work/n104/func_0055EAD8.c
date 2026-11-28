#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
extern s32 EVMF_SetCharMsg(s32 chara, s32 msg, s32 arg2, s32 arg3);
extern void *FMAP_getNpcData(s32 a0, s32 a1, s32 a2);
extern s32 FMAP_chkNpcLookAtIsEnd(void *npc);
extern void FMAP_setNpcMoveAUTO(void *npc);
/* code */
/* Event task: waits for the NPC to finish turning, shows its message, then lets it walk again and ends. */
void func_0055EAD8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    switch (work->unk10) {
    case 0:
        if (FMAP_chkNpcLookAtIsEnd(FMAP_getNpcData(-1, -1, (s16)work->unkC)) == 0) {
            work->unk10 = 1;
        }
        break;
    case 1:
        if (EVMF_SetCharMsg(work->unkC, work->unk8, 0, 1) == 0) {
            if (work->unkC != -1) {
                FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, (s16)work->unkC));
            }
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    }
}
