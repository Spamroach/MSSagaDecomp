#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
/* code */
/* Turns the NPC's z mode flag (bit 0 of flags) on or off. */
s32 FMAP_setNpcZmode(FmapNpc *npc, s32 on)
{
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (on) {
                npc->flags |= 1;
            } else {
                npc->flags &= ~1;
            }
        }
    }
    return 1;
}
