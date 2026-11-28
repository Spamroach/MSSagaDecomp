#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD808[11][2];
/* code */
/* Clears a unit's pending MS turn: kind 2 clears slot 0, kind 4 slot 1, kind 0x16 both (party members are indexed by character). */
void SentoNaibu_DelMsTurn(u8 id, s8 kind)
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
    } else {
        return;
    }
    switch (kind) {
    case 2:
        D_005DD808[idx][0] = 0xFF;
        break;
    case 4:
        D_005DD808[idx][1] = 0xFF;
        break;
    case 0x16:
        D_005DD808[idx][0] = 0xFF;
        D_005DD808[idx][1] = 0xFF;
        break;
    default:
        while (1) {
        }
    }
}
