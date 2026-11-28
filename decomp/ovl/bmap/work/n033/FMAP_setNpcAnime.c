#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
extern s32 func_0052E820(void *anim, s16 id, s32 mode, f32 speed, f32 start);
/* code */
/* Starts an animation on the NPC and returns the one that was playing. */
s32 FMAP_setNpcAnime(FmapNpc *npc, s16 anime, s32 mode, f32 speed, f32 start)
{
    s32 type;
    s32 prev;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            prev = npc->animWork[3];
            if (prev == -1) {
                prev = npc->animWork[1];
            }
            npc->anime = anime;
            func_0052E820(npc->animWork, anime, mode, speed, start);
            npc->animeNext = anime;
        }
    }
    return prev;
}
