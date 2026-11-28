#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
extern void func_00538D40(s16 npcId, s16 targetId);
/* code */
/* Makes an NPC turn to follow the NPC targetId. */
void FMAP_setNpcFollowOnNpc(FmapNpc *npc, s16 targetId)
{
    func_00538D40(npc->model, targetId);
}
