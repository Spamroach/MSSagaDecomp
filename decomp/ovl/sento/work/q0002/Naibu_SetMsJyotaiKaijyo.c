#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_HpZogen(u8 id, s32 amount);
extern s32 TekiMikataHantei(u8 id);
/* code */
/* Cures one MS status ailment of a party member or enemy (22 = all of them); returns 1 if something was cured, 0 if not, -1 for an invalid unit or ailment. */
s32 Naibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    s32 *flags;
    s32 bit;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[id - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 1) {
            *flags &= 0xFFFFFFFE;
            return 1;
        }
        return 0;
    case 6:
        if (*flags & 0x40) {
            *flags &= 0xFFFFFFBF;
            return 1;
        }
        return 0;
    case 22:
        if (*flags == 0) {
            return 0;
        }
        bit = 1;
        if (*flags & 0x40) {
            Naibu_HpZogen(id, 1);
        }
        for (i = 0; i < 19; i++) {
            if (GLB_DATA->unk225AD == 5) {
                SentoNaibu_DelMsTurn(id, jyotai);
            }
            *flags &= ~bit;
            bit <<= 1;
        }
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetMsJyotaiKaijyo(id, jyotai);
        }
        return -1;
    }
    return -1;
}
