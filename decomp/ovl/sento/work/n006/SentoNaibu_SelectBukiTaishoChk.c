#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_BukiShiyoChk(u8 id, u16 bukiNo);
/* code */
/* Checks whether a unit may attack a target with a weapon (target exists and is not destroyed): 0 = yes, -1 = no. */
s32 SentoNaibu_SelectBukiTaishoChk(u8 id, u8 target, u16 bukiNo)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 i;

    Naibu_GetMsJyotaiIjyo(target, msJyotai);
    if (Naibu_GetCharJyotaiIjyo(target, charJyotai) == -1) {
        return -1;
    }
    if (SentoNaibu_BukiShiyoChk(id, bukiNo) == -1) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        if (msJyotai[i] == 6) {
            return -1;
        }
    }
    return 0;
}
