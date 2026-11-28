#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern s32 func_00562130(u16 waza);
/* code */
/* Rolls whether a charge attack's status effect lands on the target (1 = it does); the chance comes from the weapon used (the user's first equipped weapon of kind 0 when needed, item 0x261 if none). */
s32 func_00563C90(u8 userNo, u8 targetNo, u16 chargeNo, u16 weapon)
{
    s16 items[8];
    s16 kinds[8];
    s32 i;
    GlbRec12024 *charge;

    if (Naibu_MsJyotaiChk(targetNo, 4) == 1 || Naibu_CharJyotaiChk(targetNo, 2) == 1) {
        return 1;
    }
    charge = &GLB_DATA->unk12024[chargeNo];
    switch (charge->unk1F) {
    case 0:
    case 4:
        return 1;
    case 3:
        if (func_00562130(weapon) == 1) {
            goto roll;
        }
    case 1:
        SentoNaibu_GetSobiBuki(userNo, (u16 *)items, (u16 *)kinds);
        weapon = 0xFFFF;
        for (i = 0; i < 6; i++) {
            if (items[i] == -1) {
                break;
            }
            if (kinds[i] == 0) {
                weapon = items[i];
                break;
            }
        }
        if (weapon == 0xFFFF) {
            weapon = 0x261;
        }
    case 2:
    roll:
        return ((RND_Godo0() >> 8) * 100 >> 24) < GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapon].unk20].unk4;
    default:
        return 0;
    }
}
