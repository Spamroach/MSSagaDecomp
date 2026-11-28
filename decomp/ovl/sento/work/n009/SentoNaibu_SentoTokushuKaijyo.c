#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DD850[11];
extern u8 D_005DD880[110];
extern s32 SentoNaibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai);
/* code */
/* Removes battle special state `kind` from a unit (turn-limited kinds also cure the MS ailments they caused); 1 if removed, 0 if not set, -1 for an invalid unit. */
s32 SentoNaibu_SentoTokushuKaijyo(u8 id, s8 kind)
{
    s32 side;
    u8 slot;
    s32 row;
    s32 no; /* the flag bit, then the turn counter index */

    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        s32 *flags = &D_005DD850[slot];

        no = 1 << kind;
        if (*flags & no) {
            *flags &= ~no;
            return 1;
        }
        return 0;
    }
    no = kind - 19;
    row = slot * 10;
    switch (kind) {
    case 19:
        return SentoNaibu_SetMsJyotaiKaijyo(id, 16);
    case 20:
    case 22:
        if (D_005DD880[row + no] == 0) {
            return 0;
        }
        D_005DD880[row + no] = 0;
        return 1;
    case 21:
        if (D_005DD880[row + no] != 0) {
            SentoNaibu_SetMsJyotaiKaijyo(id, 16);
            SentoNaibu_SetMsJyotaiKaijyo(id, 8);
            D_005DD880[row + no] = 0;
            return 1;
        }
        return 0;
    case 23:
        if (D_005DD880[row + no] != 0) {
            SentoNaibu_SetMsJyotaiKaijyo(id, 16);
            SentoNaibu_SetMsJyotaiKaijyo(id, 12);
            SentoNaibu_SetMsJyotaiKaijyo(id, 8);
            D_005DD880[row + 23] = 0; /* sic: clears an entry of the next unit */
            return 1;
        }
        return 0;
    case 24:
        if (D_005DD880[row + no] == 0) {
            return 0;
        }
        D_005DD880[row + no] = 0;
        return 1;
    default:
        for (;;) {
        }
    }
}
