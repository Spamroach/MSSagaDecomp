#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
extern s32 TekiMikataHantei(u8 id);
extern s32 Naibu_GetMsTokushu(u8 no, s8 kind);
/* code */
/* Gives the unit's MS a status ailment: returns 1 if it was set, 2 if the unit already has it (or a stronger one), 3 if the MS is immune, -1 for an invalid unit or ailment. */
s32 Naibu_SetMsJyotaiIjyo(u8 no, s8 jyotai)
{
    s8 list[6];
    s32 count;
    s32 i;
    s32 side;
    s32 *flags;

    count = Naibu_GetMsJyotaiIjyo(no, list);
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 2;
        }
    }
    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk8;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 2) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 1) != 0) {
            return 3;
        }
        *flags |= 1;
        return 1;
    case 1:
        if (Naibu_GetMsTokushu(no, 1) != 0) {
            return 2;
        }
        if (*flags & 2) {
            return 2;
        }
        *flags = (*flags & 0xFFFFFFFE) | 2;
        return 1;
    case 6:
        if (*flags & 0x40) {
            return 2;
        }
        *flags = 0x40;
        if (side == 1) {
            GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6 &= 0x30;
        } else {
            GLB_DATA->unk12F60[no - 6].unkA &= 0x30;
        }
        return 1;
    default:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetMsJyotaiIjyo(no, jyotai);
        }
        return -1;
    }
}
