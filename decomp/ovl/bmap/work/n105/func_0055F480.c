#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern s32 MEFFECT_EffectDel(s32 handle);
extern s32 D_00597138[5];
/* code */
/* Event task: waits until the effect in slot work->unk8 has finished, then deletes it, frees the slot and ends. */
void func_0055F480(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_EffectGetWork(D_00597138[work->unk8])->unk0 == 0xFF) {
        MEFFECT_EffectDel(D_00597138[work->unk8]);
        D_00597138[work->unk8] = -1;
        SYS_DelTask(task);
    }
}
