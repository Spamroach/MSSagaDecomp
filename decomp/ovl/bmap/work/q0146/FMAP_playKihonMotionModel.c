#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Puts model `model` back into its basic (standing) animation. */
void FMAP_playKihonMotionModel(s16 model)
{
    FmapNpc *npc;
    s16 anime;

    npc = (FmapNpc *)func_0052A270(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        switch (FMAP_ChkID(npc->model)) {
        case 0:
            anime = npc->animeIdle;
            if (anime == -1) {
                anime = func_0052E240(npc->model, 2);
            }
            break;
        case 1:
            anime = func_0052E240(npc->model, 1);
            break;
        }
        FMAP_setNpcAnime(npc, anime, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
    }
}
