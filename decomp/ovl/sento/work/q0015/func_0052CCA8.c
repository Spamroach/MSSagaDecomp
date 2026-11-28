#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Target filter for kind 13: an enemy of the same type in state 2 or 3 is excluded, otherwise the
 * candidate needs a charge count of at least 3. */
s32 func_0052CCA8(BlgEnemy *other, BlgEnemy *e, s32 kind)
{
    if (kind == 13) {
        if (other->tekiNo == e->tekiNo && (u32)(other->unk45 - 2) < 2) {
            return 0;
        }
        if (e->maxWeaponCharge < 3) {
            return 0;
        }
    }
    return 1;
}
