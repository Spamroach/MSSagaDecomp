#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_ChargeCmdChk(u8 id);
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern s32 func_005203F8(u8 id, u16 chargeNo);
/* code */
/* Checks whether a unit can use a charge skill now (charge command allowed, enough charge, no blocking status): 0 = yes, -1 = no. */
s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 side;
    u8 needCharge;
    s32 msCount;
    s32 charCount;
    s32 i;

    side = TekiMikataHantei(id);
    if (side < 0) {
        return -1;
    }
    if (SentoNaibu_ChargeCmdChk(id) == -1) {
        return -1;
    }
    needCharge = GLB_DATA->unk12024[chargeNo].unk18;
    if ((u8)SentoNaibu_GetNowCharge(id) < needCharge) {
        return -1;
    }
    msCount = Naibu_GetMsJyotaiIjyo(id, msJyotai);
    charCount = Naibu_GetCharJyotaiIjyo(id, charJyotai);
    for (i = 0; i < msCount; i++) {
        if (msJyotai[i] == 4) {
            return -1;
        }
        if (msJyotai[i] == 2 && side == 1) {
            return -1;
        }
    }
    for (i = 0; i < charCount; i++) {
        if (charJyotai[i] == 2) {
            return -1;
        }
    }
    return func_005203F8(id, chargeNo);
}
