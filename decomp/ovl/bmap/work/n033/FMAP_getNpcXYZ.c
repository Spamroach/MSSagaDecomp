#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
/* code */
/* Reads the NPC's position into the given pointers (each may be NULL). */
s32 FMAP_getNpcXYZ(FmapNpc *npc, f32 *x, f32 *y, f32 *z)
{
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (x != NULL) {
                *x = npc->pos[0];
            }
            if (y != NULL) {
                *y = npc->pos[1];
            }
            if (z != NULL) {
                *z = npc->pos[2];
            }
        }
    }
    return 1;
}
