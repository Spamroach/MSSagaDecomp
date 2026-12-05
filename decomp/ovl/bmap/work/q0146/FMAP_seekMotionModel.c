#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Moves the current animation time of model `model` by `delta`, wrapped into the animation's length. */
void FMAP_seekMotionModel(s16 model, f32 delta)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_0052A270(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (FMAP_NPC_ANIM(npc)->next != -1) {
            FMAP_NPC_ANIM(npc)->nextTime += delta;
            while (FMAP_NPC_ANIM(npc)->nextTime < 0.0) {
                FMAP_NPC_ANIM(npc)->nextTime += B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF);
            }
            while (FMAP_NPC_ANIM(npc)->nextTime > B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF)) {
                FMAP_NPC_ANIM(npc)->nextTime -= B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF);
            }
        } else if (FMAP_NPC_ANIM(npc)->no != -1) {
            FMAP_NPC_ANIM(npc)->time += delta;
            while (FMAP_NPC_ANIM(npc)->time < 0.0) {
                FMAP_NPC_ANIM(npc)->time += B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF);
            }
            while (FMAP_NPC_ANIM(npc)->time > B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF)) {
                FMAP_NPC_ANIM(npc)->time -= B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF);
            }
        }
    }
}
