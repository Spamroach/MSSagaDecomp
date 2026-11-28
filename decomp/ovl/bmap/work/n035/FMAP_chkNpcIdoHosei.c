#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[2]; u16 unk4; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
extern s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags);
/* code */
/* Corrects an NPC's move towards dest against the map collision (result written back into the NPC). */
s32 FMAP_chkNpcIdoHosei(FmapNpc *npc, f32 *dest, f32 *hit)
{
    f32 pos[3];
    f32 move[3];

    if (npc == NULL) {
        return 0;
    }
    pos[0] = npc->pos[0];
    pos[1] = npc->pos[1];
    pos[2] = npc->pos[2];
    move[0] = dest[0] - pos[0];
    move[1] = dest[1] - pos[1];
    move[2] = dest[2] - pos[2];
    return func_005227C8(hit, move, pos, (f32 *)npc, 3);
}
