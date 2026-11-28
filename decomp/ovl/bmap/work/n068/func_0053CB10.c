#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
typedef struct FmapTaskEffWork { u8 pad0[0xF2]; s16 effect; } FmapTaskEffWork;
/* code */
/* Clears the flag byte of the field-map task's attached effect, if it has one. */
void func_0053CB10(void)
{
    s16 handle = ((FmapTaskEffWork *)FMAP_glb_task_info->state)->effect;

    if (handle != -1) {
        MEFFECT_EffectGetWork(handle)->unk1 = 0;
    }
}
