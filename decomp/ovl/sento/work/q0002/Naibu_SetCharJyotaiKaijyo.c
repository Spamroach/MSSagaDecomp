#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 TekiMikataHantei(u8 id);
/* code */
/* Cures a pilot status ailment of a party member or enemy (10 = all, 4 and 5 = the two stages of one ailment); returns 1 if something was cured, 0 if not, -1 for an invalid unit. */
s32 Naibu_SetCharJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    u16 *flags;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[id - 6].unkA;
    } else {
        return -1;
    }
    if (jyotai == 10) {
        if (*flags != 0) {
            *flags = 0;
            if (GLB_DATA->unk225AD == 5) {
                SentoNaibu_DelCharTurn(id, 10);
                return 1;
            }
        }
    } else if (jyotai == 4) {
        if (*flags & 0x10) {
            *flags &= ~0x10;
            return 1;
        }
    } else if (jyotai == 5) {
        if (*flags & 0x20) {
            *flags &= ~0x20;
            *flags |= 0x10;
            return 1;
        }
    } else if (GLB_DATA->unk225AD == 5) {
        return SentoNaibu_SetCharJyotaiKaijyo(id, jyotai);
    }
    return 0;
}
