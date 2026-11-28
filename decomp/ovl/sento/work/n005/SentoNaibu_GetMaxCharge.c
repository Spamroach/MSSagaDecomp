#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD8F0[5];
/* code */
/* Returns the maximum charge of a unit: always 10 for party members, the per-enemy value for enemies, -1 if the unit does not exist. */
s32 SentoNaibu_GetMaxCharge(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return 10;
    }
    if (side == 2) {
        id -= 6;
        return D_005DD8F0[id];
    }
    return -1;
}
