#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcFollow { s16 npcId; s16 targetId; s32 model; s8 state; u8 pad9[3]; f32 angle; s16 neckAnim; u8 pad12[2]; } FmapNpcFollow;
extern FmapNpcFollow D_00630C98[8];
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
/* code */
/* Returns 1 when the NPC's follow slot has finished turning (or there is none). */
s32 FMAP_chkNpcFollowIsEnd(FmapNpcEntry *npc)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npc->id) {
            if (D_00630C98[i].state < 3) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
