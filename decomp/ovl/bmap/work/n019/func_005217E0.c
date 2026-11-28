#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapEncount { u8 pad0[2]; u16 unk2[5]; s8 unkC; u8 padD; s16 unkE; s16 unk10[5]; u8 unk1A; s8 unk1B; } FmapEncount;
extern FmapEncount FMAP_glb_encount;
extern u8 enemyCharaLevel[];
/* code */
/* Returns 1 when the party's best level reaches the strongest pending enemy's level plus the signed 7-bit level offset at 0x01FFFD20. */
s32 func_005217E0(void)
{
    s16 enemyLevel;
    s32 partyLevel;
    s32 level;
    s16 i;
    s32 offset;

    if (*(s16 *)0x01FFFD1C <= 0 || (*(u8 *)0x01FFFD20 & 0x7F) == 0) {
        return 0;
    }
    enemyLevel = 0;
    for (i = 0; i < 5; i++) {
        if (FMAP_glb_encount.unk10[i] != -1) {
            if (enemyLevel < (s8)enemyCharaLevel[GLB_DATA->unk12FB0[FMAP_glb_encount.unk10[i]].unk4]) {
                enemyLevel = (s8)enemyCharaLevel[GLB_DATA->unk12FB0[FMAP_glb_encount.unk10[i]].unk4];
            }
        }
    }
    partyLevel = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
            level = GLB_DATA->unk1880[GLB_DATA->unkB90[i].unk0].unkE;
            if (partyLevel < level) {
                partyLevel = level;
            }
        }
    }
    offset = *(u8 *)0x01FFFD20 & 0x7F;
    if ((s8)offset & 0x40) {
        offset |= ~0x7F;
    }
    return partyLevel >= enemyLevel + offset;
}
