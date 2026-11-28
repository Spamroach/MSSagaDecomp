#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpc { u16 type; u8 pad2[0x16]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x19]; s16 linkNo; f32 target[3]; } FmapNpc;
/* code */
/* Sets the NPC's rotation angles. */
void FMAP_setNpcRoteto(FmapNpc *npc, f32 rx, f32 ry, f32 rz)
{
    if (npc != NULL) {
        s32 type = npc->type;
        if (type < 3) {
            if (type >= 0) {
                npc->rot[0] = rx;
                npc->rot[1] = ry;
                npc->rot[2] = rz;
            }
        }
    }
}
