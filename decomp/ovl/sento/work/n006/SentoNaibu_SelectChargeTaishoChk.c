#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo);
/* code */
/* Checks whether a unit may use a charge skill on a target (destroyed targets only for skills 0x23, 0x24, 0x27): 0 = yes, -1 = no. */
s32 SentoNaibu_SelectChargeTaishoChk(u8 id, u8 target, u16 chargeNo)
{
    s8 msJyotai[16];

    if (Naibu_GetMsJyotaiIjyo(target, msJyotai) == -1) {
        return -1;
    }
    if (SentoNaibu_ChargeShiyoChk(id, chargeNo) == -1) {
        return -1;
    }
    /* a destroyed target (status 6) only takes the revival-type skills; "while" is what the original compiled from */
    while (msJyotai[0] == 6) {
        if (chargeNo == 0x23 || chargeNo == 0x24 || chargeNo == 0x27) {
            return 0;
        }
        return -1;
    }
    return 0;
}
