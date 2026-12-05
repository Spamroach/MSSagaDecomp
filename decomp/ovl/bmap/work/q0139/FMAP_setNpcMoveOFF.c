#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Ends the NPC's scripted move: blends it back to its standing animation and clears the move/turn flags. */
s32 FMAP_setNpcMoveOFF(void *npcPtr)
{
    FmapNpc *npc = npcPtr;
    s16 anim;
    s16 handle;

    if (npc == NULL) {
        return 0;
    }
    switch (FMAP_ChkID(npc->model)) {
    case 0:
        anim = npc->anime;
        if (npc->anime == -1) {
            anim = npc->animeIdle;
        }
        break;
    case 1:
        if (npc->animeIdle != -1) {
            anim = npc->animeIdle;
        } else {
            anim = func_0052E240(npc->model, 1);
        }
        break;
    case 10:
        anim = -1;
        break;
    }
    if (anim != -1) {
        handle = FMAP_AnHandleSerch(anim);
        ((FmapAnimBlend *)npc->animWork)->next = anim;
        ((FmapAnimBlend *)npc->animWork)->nextSpeed = 1.0f;
        ((FmapAnimBlend *)npc->animWork)->unk28 = NULL;
        ((FmapAnimBlend *)npc->animWork)->nextSub = handle;
        ((FmapAnimBlend *)npc->animWork)->nextTime = 0.0f;
        if (handle != -1 && ((FmapAnimBlend *)npc->animWork)->curSub != -1) {
            ((FmapAnimBlend *)npc->animWork)->nextTime = B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF) * ((FmapAnimBlend *)npc->animWork)->curTime
                              / B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->curSub & 0x7FFF);
            while (B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF) < ((FmapAnimBlend *)npc->animWork)->nextTime) {
                ((FmapAnimBlend *)npc->animWork)->nextTime -= B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF);
            }
        }
        ((FmapAnimBlend *)npc->animWork)->blend = 0.0f;
        ((FmapAnimBlend *)npc->animWork)->blendTime = 0.2f;
    }
    npc->flags = (npc->flags & ~6) | 0x800;
    return 1;
}
