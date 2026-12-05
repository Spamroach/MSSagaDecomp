#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 while model `model` is still playing a motion, 0 when it is back in its idle animation or missing. */
s32 FMAP_statMotionModel(s16 model)
{
    FmapNpc *npc; /* animWork[1] = current animation, [2] = animation number (0x8000: one-shot), [3] = requested one */

    npc = (FmapNpc *)func_0052A270(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (npc->animeIdle != -1) {
            if (npc->animWork[3] != -1) {
                return 1;
            }
            if (npc->animWork[1] == -1 || npc->animeIdle == npc->animWork[1]) {
                return 0;
            }
            if (npc->animWork[2] != -1) {
                if (!(npc->animWork[2] & 0x8000)) {
                    return 1;
                }
                if (FMAP_chkNpcAnimeIsEnd(npc)) {
                    return 0;
                }
            }
        } else {
            if (FMAP_chkNpcAnimeIsEnd(npc)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
