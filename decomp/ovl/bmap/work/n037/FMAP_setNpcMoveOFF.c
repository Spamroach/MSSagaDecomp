#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; s16 unk3E; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[4]; s16 animHandle; u8 pad5E[6]; f32 unk64; f32 unk68; f32 unk6C; f32 unk70; f32 unk74; f32 unk78; void *unk7C; u8 pad80[2]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
extern s32 FMAP_ChkID(s16 id);
extern s16 func_0052E240(s16 id, s32 kind);
extern s16 FMAP_AnHandleSerch(s16 anim);
/* code */
/* Ends the NPC's scripted move: switches it to its standing animation and clears the move/turn flags. */
s32 FMAP_setNpcMoveOFF(FmapNpc *npc)
{
    s16 anim;
    s16 handle;

    if (npc == NULL) {
        return 0;
    }
    switch (FMAP_ChkID(npc->model)) {
    case 0:
        anim = npc->anime;
        if (npc->anime == -1) {
            anim = npc->unk3E;
        }
        break;
    case 1:
        if (npc->unk3E != -1) {
            anim = npc->unk3E;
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
        npc->animWork[3] = anim;
        npc->unk70 = 1.0f;
        npc->unk7C = NULL;
        npc->animHandle = handle;
        npc->unk6C = 0.0f;
        if (handle != -1 && npc->animWork[2] != -1) {
            npc->unk6C = B3D_GetAnimationDuration(npc->animHandle & 0x7FFF) * npc->unk64
                         / B3D_GetAnimationDuration(npc->animWork[2] & 0x7FFF);
            while (B3D_GetAnimationDuration(npc->animHandle & 0x7FFF) < npc->unk6C) {
                npc->unk6C -= B3D_GetAnimationDuration(npc->animHandle & 0x7FFF);
            }
        }
        npc->unk78 = 0.0f;
        npc->unk74 = 0.2f;
    }
    npc->flags = (npc->flags & ~6) | 0x800;
    return 1;
}
