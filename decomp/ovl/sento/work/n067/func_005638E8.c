#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
/* code */
/* Rolls whether a technique's status effect lands on the target (1 = it does); the chance compares the user's intelligence or spirit with the target's. */
s32 func_005638E8(u8 userNo, u8 targetNo, u16 techNo, u8 strong)
{
    s16 userChiryoku;
    s16 userSeishin;
    s16 userHanno;
    s16 targetChiryoku;
    s16 targetSeishin;
    GlbRec116D8 *tech;
    s32 chance;

    if (Naibu_MsJyotaiChk(targetNo, 4) == 1 || Naibu_CharJyotaiChk(targetNo, 2) == 1) {
        return 1;
    }
    /* called through int-returning prototypes, as in the original build */
    userChiryoku = Naibu_GetCharChiryoku(userNo);
    userSeishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(userNo);
    userHanno = Naibu_GetCharHanno(userNo);
    targetChiryoku = Naibu_GetCharChiryoku(targetNo);
    targetSeishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(targetNo);
    tech = &GLB_DATA->unk116D8[techNo];
    switch (tech->unk1F) {
    case 0:
    case 13:
        return 1;
    case 8:
        if (strong == 0) {
            return 1;
        }
    case 1:
        chance = userChiryoku / 4 + 90 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 9:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 80 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 10:
        if (strong == 0) {
            return 1;
        }
    case 2:
        chance = userChiryoku / 4 + 70 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 11:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 60 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 12:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 50 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 3:
        chance = userSeishin / 4 + 90 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 4:
        chance = userSeishin / 4 + 80 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 5:
        chance = userSeishin / 4 + 70 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 6:
        chance = userSeishin / 4 + 60 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 7:
        chance = userSeishin / 4 + 50 - (targetSeishin / 8 + userHanno / 8);
        break;
    }
    return ((RND_Godo0() >> 8) * 100 >> 24) < chance;
}
