#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
/* code */
/* Returns 1 while the NPC has an active (not ended) follow slot. */
s32 func_00538CE0(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npcId) {
            if (D_00630C98[i].state == 4) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
