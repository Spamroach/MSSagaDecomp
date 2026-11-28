#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 BLGA_BossCharaNo[];
/* code */
/* Returns the boss table index of the nth occurrence of chara in BLGA_BossCharaNo (-1 terminated), or -1. */
s32 BLGF_LogicBoss_EnemyToBoss(s32 chara, s32 nth)
{
    s32 index;
    s32 found = 0;
    s32 id;

    for (index = 0; (id = BLGA_BossCharaNo[index]) >= 0; index++) {
        if (id == chara) {
            if (found == nth) {
                return index;
            }
            found++;
        }
    }
    return -1;
}
