#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; s16 unk3E; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[4]; s16 animHandle; u8 pad5E[6]; f32 unk64; f32 unk68; f32 unk6C; f32 unk70; f32 unk74; f32 unk78; void *unk7C; u8 pad80[2]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
/* code */
/* Starts walking the NPC towards the NPC targetId at the given speed. */
s32 FMAP_setNpcMoveNPC(FmapNpc *npc, s16 targetId, f32 speed)
{
    if (npc == NULL) {
        return 0;
    }
    npc->moveSpeed = speed;
    npc->moveMode = targetId;
    npc->flags |= 0x804;
    return 1;
}
