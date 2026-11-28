#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst);
extern s32 TekiMikataHantei(u8 id);
extern s32 Naibu_GetMsTokushu(u8 no, s8 kind);
/* code */
/* Gives the unit's pilot a status ailment (4 escalates to 5 when already present): returns 1 if it was set, 2 if the pilot already has it, 3 if immune, -1 for an invalid unit or ailment. */
s32 Naibu_SetCharJyotaiIjyo(u8 no, s8 jyotai)
{
    s8 list[4];
    s32 count;
    s32 i;
    s32 side;
    u16 *flags;

    count = Naibu_GetCharJyotaiIjyo(no, list);
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 2;
        }
    }
    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkA;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 4:
        if (Naibu_GetMsTokushu(no, 9) != 0) {
            return 3;
        }
        if (*flags & 0x10) {
            *flags = (*flags & 0xFFEF) | 0x20;
        } else {
            if (*flags & 0x20) {
                return 2;
            }
            *flags |= 0x10;
        }
        return 1;
    case 5:
        if (*flags & 0x20) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 9) != 0) {
            return 3;
        }
        *flags = (*flags & 0xFFEF) | 0x20;
        return 1;
    default:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetCharJyotaiIjyo(no, jyotai);
        }
        return -1;
    }
}
