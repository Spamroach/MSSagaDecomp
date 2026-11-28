#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
/* code */
/* Event task: fades the BGM out over unkC frames from volume unk10, then stops it and ends. */
void func_00553AE0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (work->unkC > work->slot) {
        SNDDRV_SetVolume(work->unk8, work->unk10 - work->unk10 * work->slot / work->unkC);
        work->slot++;
    } else {
        SNDDRV_StopSound(work->unk8);
        SYS_DelTask(task);
    }
}
