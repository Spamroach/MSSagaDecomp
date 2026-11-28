#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DD850[11];
extern u8 D_005DD880[110];
/* code */
/* Gives a unit battle special state `kind` (flag bit, or a turn counter for kinds 19-24); 2 if already set, -1 for an invalid unit. */
s32 SentoNaibu_SetSentoTokushu(u8 id, s8 kind)
{
    s32 side;
    u8 slot;
    s32 idx;

    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        s32 bit = 1 << kind;
        s32 *flags = &D_005DD850[slot];

        if (*flags & bit) {
            return 2;
        }
        *flags |= bit;
        return 1;
    }

    switch (kind) {
    case 19:
    case 21:
    case 23:
        kind -= 19;
        idx = slot * 10 + kind;
        D_005DD880[idx] = 6;
        return 1;
    case 20:
    case 22:
    case 24:
        kind -= 19;
        idx = slot * 10 + kind;
        D_005DD880[idx] = 2;
        return 1;
    default:
        for (;;) {
        }
    }
}
