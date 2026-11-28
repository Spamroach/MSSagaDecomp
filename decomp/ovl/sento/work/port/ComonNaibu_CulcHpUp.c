#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Returns hp raised by rate/10000 of its share of maxHp (hp * 10000 / maxHp). */
s32 ComonNaibu_CulcHpUp(s32 hp, s32 maxHp, s16 rate)
{
    return hp + rate * (hp * 10000 / maxHp) / 10000;
}
