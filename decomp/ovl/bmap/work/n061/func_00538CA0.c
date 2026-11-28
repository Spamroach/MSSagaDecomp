#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
/* code */
/* Clears all NPC follow slots. */
void func_00538CA0(void)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        D_00630C98[i].npcId = -1;
    }
}
