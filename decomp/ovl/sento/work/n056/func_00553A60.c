#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
/* code */
/* Event task: fades the BGM volume in over unk10 frames, then sets the final volume and ends. */
void func_00553A60(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 volume;

    if (work->unk14 < work->unk10) {
        volume = work->slot * work->unk14 / work->unk8;
        work->unk14++;
    } else {
        volume = work->unkC;
        SYS_DelTask(task);
    }
    SNDDRV_SetVolume(work->unk8, volume);
}
