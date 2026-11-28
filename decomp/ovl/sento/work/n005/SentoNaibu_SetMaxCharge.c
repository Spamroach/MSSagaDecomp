#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD8F0[5];
/* code */
/* Sets an enemy's maximum charge (must be < 100; party members cannot be set). Returns 0, or -1 if the unit does not exist. */
s32 SentoNaibu_SetMaxCharge(u8 id, u8 charge)
{
    s32 side;

    if (charge < 100) {
        side = TekiMikataHantei(id);
        if (side == 2) {
            D_005DD8F0[id - 6] = charge;
            return 0;
        }
        if (side == 1) {
            while (1) {
            }
        }
        return -1;
    }
    while (1) {
    }
}
