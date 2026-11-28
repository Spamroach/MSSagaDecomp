#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; } FmapNpc;
/* code */
/* Returns the NPC's queued animation number, or its current one when none is queued. */
s16 FMAP_getNpcAnime(FmapNpc *npc)
{
    s16 anime;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            anime = npc->animWork[3];
            if (anime == -1) {
                anime = npc->animWork[1];
            }
        }
    }
    return anime;
}
