#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SentoNaibu_DelCharTurn(u8 id, s8 kind);
/* code */
/* Battle version: cures a pilot status ailment (9 = ailments 0-2 together) and clears its turn counter; 1 if cured, 0 if not present, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetCharJyotaiKaijyo(u8 id, s8 jyotai)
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
    if (jyotai == 9) {
        if (*flags & 7) {
            *flags &= 0xFFFE;
            SentoNaibu_DelCharTurn(id, 0);
            *flags &= 0xFFFD;
            SentoNaibu_DelCharTurn(id, 1);
            *flags &= 0xFFFB;
            SentoNaibu_DelCharTurn(id, 2);
            return 1;
        }
        return 0;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 1) {
            *flags &= 0xFFFE;
            SentoNaibu_DelCharTurn(id, 0);
            return 1;
        }
        return 0;
    case 1:
        if (*flags & 2) {
            *flags &= 0xFFFD;
            SentoNaibu_DelCharTurn(id, 1);
            return 1;
        }
        return 0;
    case 2:
        if (*flags & 4) {
            *flags &= 0xFFFB;
            SentoNaibu_DelCharTurn(id, 2);
            return 1;
        }
        return 0;
    case 8:
        if (*flags & 0x100) {
            *flags &= 0xFEFF;
            return 1;
        }
        return 0;
    default:
        for (;;) {
        }
    }
}
