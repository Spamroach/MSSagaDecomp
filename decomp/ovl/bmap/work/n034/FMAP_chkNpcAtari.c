#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; } FmapNpc;
extern s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags);
/* code */
/* Checks the point (x, y, z) against the NPC's collision; returns whether it hits. */
s32 FMAP_chkNpcAtari(FmapNpc *npc, f32 *outY, f32 x, f32 y, f32 z)
{
    f32 pos[4];

    if (npc == NULL) {
        return 0;
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    return func_00521C80(pos, npc, outY, 3) != 0;
}
