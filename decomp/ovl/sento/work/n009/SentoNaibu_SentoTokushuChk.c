#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DD850[11];
extern u8 D_005DD880[110];
/* code */
/* Returns whether a unit has battle special state `kind` (bits 0-18 in a flag word, 19+ in a byte table); -1 for an invalid unit. */
s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind)
{
    s32 side;
    u8 slot;

    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        return D_005DD850[slot] & (1 << kind);
    }
    kind -= 19;
    return D_005DD880[slot * 10 + kind] != 0;
}
