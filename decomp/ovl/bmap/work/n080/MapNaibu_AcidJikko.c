#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Acid floor: every party member with flag bit 0 loses a twentieth of its MS's maximum value (never below 1); returns how many were hit. */
s32 MapNaibu_AcidJikko(void)
{
    s32 count = 0;
    s32 i;
    u16 *hp;
    s16 maxHp;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && (GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk8 & 1)) {
            maxHp = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk16[0];
            hp = &GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk4;
            *hp -= maxHp / 20;
            if ((s16)*hp <= 0) {
                *hp = 1;
            }
            count++;
        }
    }
    return count;
}
