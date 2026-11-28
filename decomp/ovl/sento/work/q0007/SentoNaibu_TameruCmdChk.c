#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Checks whether a unit may use the "charge" command: 0 if allowed, -1 if its charge is negative, the MS has ailment 4, the pilot has ailment 2, or the unit is invalid. */
s32 SentoNaibu_TameruCmdChk(u8 id)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 side;
    s32 charge;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        charge = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    } else if (side == 2) {
        charge = NAIBU_DATA->teki[id - 6].charge;
    } else {
        return -1;
    }
    if (charge < 0) {
        return -1;
    }
    msNum = Naibu_GetMsJyotaiIjyo(id, msJyotai);
    charNum = Naibu_GetCharJyotaiIjyo(id, charJyotai);
    if (msNum == 0 && charNum == 0) {
        return 0;
    }
    for (i = 0; i < msNum; i++) {
        if (msJyotai[i] == 4) {
            return -1;
        }
    }
    for (i = 0; i < charNum; i++) {
        if (charJyotai[i] == 2) {
            return -1;
        }
    }
    return 0;
}
