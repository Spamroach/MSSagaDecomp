#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD820[11][4];
/* code */
/* Clears a unit's pending character turn: kinds 0-2 clear that slot, kind 10 clears all four (party members are indexed by character). */
void SentoNaibu_DelCharTurn(u8 id, s8 kind)
{
    s32 side;
    u8 idx;

    if (id >= 11) {
        while (1) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        idx = GLB_DATA->unkB89[id];
    } else if (side == 2) {
        idx = id;
    }
    switch (kind) {
    case 0:
        D_005DD820[idx][0] = 0xFF;
        break;
    case 1:
        D_005DD820[idx][1] = 0xFF;
        break;
    case 2:
        D_005DD820[idx][2] = 0xFF;
        break;
    case 10:
        D_005DD820[idx][0] = 0xFF;
        D_005DD820[idx][1] = 0xFF;
        D_005DD820[idx][2] = 0xFF;
        D_005DD820[idx][3] = 0xFF;
        break;
    default:
        while (1) {
        }
    }
}
