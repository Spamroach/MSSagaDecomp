#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005202F0(u8 id, s8 kind);
/* code */
/* Battle version: gives the unit's pilot a status ailment (0-2 also start its turn counter, 8 is a separate flag); 1 if set, 2 if already set, 3 if immune or blocked, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetCharJyotaiIjyo(u8 no, s8 jyotai)
{
    s32 side;
    u16 *flags;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkA;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 0x104) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 1;
        func_005202F0(no, 0);
        return 1;
    case 1:
        if (*flags & 0x104) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 2;
        func_005202F0(no, 1);
        return 1;
    case 2:
        if (*flags & 0x100) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 4;
        func_005202F0(no, 2);
        return 1;
    case 8:
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 2;
        }
        if (*flags & 0x100) {
            return 2;
        }
        *flags |= 0x100;
        return 1;
    default:
        for (;;) {
        }
    }
}
