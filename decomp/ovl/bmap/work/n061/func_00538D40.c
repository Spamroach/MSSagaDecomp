#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
/* code */
/* Makes NPC npcId turn to follow targetId: retargets its slot (restarting the turn) or takes a free one. */
void func_00538D40(s16 npcId, s16 targetId)
{
    s16 i;

    if (npcId < 1 || npcId > 0x139) {
        return;
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npcId) {
            D_00630C98[i].targetId = targetId;
            switch (D_00630C98[i].state) {
            case 1:
                break;
            default:
                D_00630C98[i].neckAnim = -1;
                D_00630C98[i].state = 2;
                break;
            }
            return;
        }
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == -1) {
            D_00630C98[i].npcId = npcId;
            D_00630C98[i].targetId = targetId;
            D_00630C98[i].neckAnim = -1;
            D_00630C98[i].state = 1;
            return;
        }
    }
}
